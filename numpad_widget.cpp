#include "numpad_widget.h"

#include <QKeyEvent>
#include <QSqlQuery>

NumpadWidget::NumpadWidget()
    : input{"<h1></h1>"},
      done_pixmap{":/icon/check_24dp_75FB4C_FILL0_wght400_GRAD0_opsz24.svg"},
      backspace_pixmap{
          ":/icon/backspace_24dp_EA3323_FILL1_wght400_GRAD0_opsz24.svg"},
      mode{Mode::chapter}
{
    layout.addStretch(1);
    // setStyleSheet("border: 1px solid red;");
    prompt.setAlignment(Qt::AlignHCenter);
    layout.addWidget(&prompt);

    input.setAlignment(Qt::AlignHCenter);
    layout.addWidget(&input);

    for (int i{0}; i < num_key.size(); i++)
    {
        num_key.at(i).setText(QString("<h1>%1</h1>").arg(i));

        if (i != 0)
        {
            // i % 3 = 1 -> col = 1
            // i % 3 = 2 -> col = 2
            // i % 3 = 0 -> col = 3
            if (i % 3 == 0)
            {
                grid_layout.addWidget(&num_key.at(i), i / 3 - 1, 3);
            }
            else
            {
                grid_layout.addWidget(&num_key.at(i), i / 3, i % 3);
            }
        }

        connect(&num_key.at(i), &RichTextButton::clicked,
                [this, i]()
                {
                    input_text.append(QString::number(i));
                    input.setText(QString("<h1>%1</h1>").arg(input_text));
                });
    }
    grid_layout.addWidget(&num_key.at(0), 3, 1);

    backspace_key.setPixmap(backspace_pixmap);
    connect(&backspace_key, &RichTextButton::clicked,
            [this]()
            {
                input_text.chop(1);
                input.setText(QString("<h1>%1</h1>").arg(input_text));
            });
    grid_layout.addWidget(&backspace_key, 3, 2);

    done_key.setPixmap(done_pixmap);
    connect(&done_key, &RichTextButton::clicked,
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
                                     .arg(get_max_chapter_task.book)
                                     .arg(chapter)};
                        QSqlQuery query{sql};
                        while (query.next())
                        {
                            max_verse = query.value(0).toInt();
                        }
                        prompt.setText(QString("<h1>%1 %2:(1 to %3)</h1>")
                                           .arg(get_max_chapter_task.book)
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
                                       .arg(get_max_chapter_task.book)
                                       .arg(max_chapter));
                    input_text.clear();
                    input.setText(QString("<h1>%1</h1>").arg(input_text));
                    mode = Mode::chapter;
                    emit go_next(get_max_chapter_task.book, chapter, verse,
                                 max_verse);
                    break;
                }
            });
    connect(&get_max_chapter_task, &GetMaxChapterTask::finished,
            [this](int max_chapter)
            {
                prompt.setText(QString("<h1>%1 (1 to %2)</h1>")
                                   .arg(get_max_chapter_task.book)
                                   .arg(max_chapter));
                emit loaded();
            });
    grid_layout.addWidget(&done_key, 3, 3);

    grid_layout.addWidget(&spacer_1, 0, 0);
    grid_layout.addWidget(&spacer_2, 0, 4);

    layout.addLayout(&grid_layout);
    layout.addStretch(1);
    setLayout(&layout);
}

void NumpadWidget::set_book(const QString &book)
{
    get_max_chapter_task.book = book;

    QThreadPool::globalInstance()->start(&get_max_chapter_task);

    emit loading();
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
            prompt.setText(QString("<h1>%1 (1 to %2)</h1>")
                               .arg(get_max_chapter_task.book)
                               .arg(max_chapter));
            input_text.clear();
            input.setText(QString("<h1>%1</h1>").arg(input_text));
            mode = Mode::chapter;
            break;
        }
        break;
    }
}

void GetMaxChapterTask::run()
{
    auto sql{QString(R"sql(
        SELECT MAX("Chapter") FROM "bsb" WHERE "Book" = '%1';
    )sql")
                 .arg(book)};
    QSqlQuery query{sql};

    emit finished(query.value(0).toInt());
}