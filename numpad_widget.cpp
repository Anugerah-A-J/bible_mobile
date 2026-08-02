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
        num_key.at(i).setText(QString::number(i));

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
    }
    layout.addWidget(&num_key.at(0), 6, 1);

    backspace_key.setIcon(
        QIcon(":/icon/backspace_24dp_EA3323_FILL1_wght400_GRAD0_opsz24.svg"));
    connect(&backspace_key, &QAbstractButton::clicked,
            [this]()
            {
                auto input_text{input.text()};
                input_text.chop(1);
                input.setText(input_text);
            });
    layout.addWidget(&backspace_key, 6, 2);

    enter_key.setIcon(
        QIcon(":/icon/check_24dp_75FB4C_FILL0_wght400_GRAD0_opsz24.svg"));
    connect(&enter_key, &QAbstractButton::clicked,
            [this]()
            {
                switch (mode)
                {
                case Mode::chapter:
                    input.setText("");
                    qDebug() << "Back: Numpad to Book";
                    emit go_back();
                    break;
                case Mode::verse:
                    prompt.setText(book);
                    input.setText("");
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

    this->prompt.setText(book + " (1 to " + QString::number(max_chapter) + ")");
}

void NumpadWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        switch (mode)
        {
        case Mode::chapter:
            input.setText("");
            qDebug() << "Back: Numpad to Book";
            emit go_back();
            break;
        case Mode::verse:
            prompt.setText(book);
            input.setText("");
            break;
        }
        break;
    }
}