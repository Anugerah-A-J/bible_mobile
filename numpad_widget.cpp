#include "numpad_widget.h"

#include <QKeyEvent>
#include <QSqlQuery>

NumpadWidget::NumpadWidget() : mode{Mode::chapter}
{
    // setStyleSheet("border: 1px solid red;");
    prompt.setAlignment(Qt::AlignHCenter);
    layout.addWidget(&prompt, 1, 1, 1, 3);

    input.setAlignment(Qt::AlignHCenter);
    layout.addWidget(&input, 2, 1, 1, 3);

    for (int i{0}; i < num_key.size(); i++)
    {
        num_key.at(i).setText(
            QString(
                "<h1 align=\"center\"><a href=\"%1\">&nbsp;%1&nbsp;</a></h1>")
                .arg(i));

        if (i != 0)
        {
            // i % 3 = 1 -> col = 1
            // i % 3 = 2 -> col = 2
            // i % 3 = 0 -> col = 3
            if (i % 3 == 0)
            {
                layout.addWidget(&num_key.at(i), i / 3 + 2, 3);
            }
            else
            {
                layout.addWidget(&num_key.at(i), i / 3 + 3, i % 3);
            }
        }

        connect(&num_key.at(i), &QLabel::linkActivated,
                [this, i](const QString &link)
                {
                    input_text.append(link);
                    input.setText(QString("<h1>%1</h1>").arg(input_text));
                });
    }
    layout.addWidget(&num_key.at(0), 6, 1);

    // backspace_key.setIcon(
    //     QIcon(":/icon/backspace_24dp_EA3323_FILL1_wght400_GRAD0_opsz24.svg"));
    backspace_key.setText(
        QString("<h1 align=\"center\"><a href=\"%1\">&nbsp;%1&nbsp;</a></h1>")
            .arg(backspace_symbol));
    // connect(&backspace_key, &QAbstractButton::clicked,
    connect(&backspace_key, &QLabel::linkActivated,
            [this]()
            {
                input_text.chop(1);
                input.setText(QString("<h1>%1</h1>").arg(input_text));
            });
    layout.addWidget(&backspace_key, 6, 2);

    // enter_key.setIcon(
    //     QIcon(":/icon/check_24dp_75FB4C_FILL0_wght400_GRAD0_opsz24.svg"));
    enter_key.setText(
        QString("<h1 align=\"center\"><a href=\"%1\">&nbsp;%1&nbsp;</a></h1>")
            .arg(enter_symbol));
    // connect(&enter_key, &QAbstractButton::clicked,
    connect(&enter_key, &QLabel::linkActivated,
            [this]()
            {
                switch (mode)
                {
                case Mode::chapter:
                    chapter = 1;
                    if (!input_text.isEmpty())
                    {
                        chapter =
                            std::clamp(input_text.toInt(), 1, max_chapter);
                    }
                    {
                        auto sql{QString(R"sql(
                            SELECT MAX("Verse") FROM "bsb" WHERE "Book" = '%1' AND "Chapter" = '%2';
                        )sql")
                                     .arg(book)
                                     .arg(chapter)};
                        QSqlQuery query{sql};
                        while (query.next())
                        {
                            max_verse = query.value(0).toInt();
                        }
                        prompt.setText(QString("<h1>%1 %2:(1 to %3)</h1>")
                                           .arg(book)
                                           .arg(chapter)
                                           .arg(max_verse));
                    }
                    input_text.clear();
                    input.setText(QString("<h1>%1</h1>").arg(input_text));
                    mode = Mode::verse;
                    break;
                case Mode::verse:
                    verse = 1;
                    if (!input_text.isEmpty())
                    {
                        verse = std::clamp(input_text.toInt(), 1, max_verse);
                    }
                    prompt.setText(QString("<h1>%1 (1 to %2)</h1>")
                                       .arg(book)
                                       .arg(max_chapter));
                    input_text.clear();
                    input.setText(QString("<h1>%1</h1>").arg(input_text));
                    mode = Mode::chapter;
                    emit go_next(book, chapter, verse);
                    break;
                }
            });
    layout.addWidget(&enter_key, 6, 3);

    layout.setRowStretch(0, 1);
    layout.setRowStretch(7, 1);
    layout.setColumnStretch(0, 1);
    layout.setColumnStretch(4, 1);
    setLayout(&layout);
}

void NumpadWidget::set_book(const QString &book)
{
    this->book = book;

    auto sql{QString(R"sql(
        SELECT MAX("Chapter") FROM "bsb" WHERE "Book" = '%1';
    )sql")
                 .arg(book)};
    QSqlQuery query{sql};

    while (query.next())
    {
        max_chapter = query.value(0).toInt();
    }

    this->prompt.setText(
        QString("<h1>%1 (1 to %2)</h1>").arg(book).arg(max_chapter));
}

void NumpadWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        switch (mode)
        {
        case Mode::chapter:
            input_text.clear();
            input.setText(QString("<h1>%1</h1>").arg(input_text));
            emit go_back();
            break;
        case Mode::verse:
            prompt.setText(
                QString("<h1>%1 (1 to %2)</h1>").arg(book).arg(max_chapter));
            input_text.clear();
            input.setText(QString("<h1>%1</h1>").arg(input_text));
            mode = Mode::chapter;
            break;
        }
        break;
    }
}