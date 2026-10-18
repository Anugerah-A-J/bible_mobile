#include "numpad_widget.h"
#include "book_widget.h"

#include <QKeyEvent>
#include <QSqlQuery>

NumpadWidget::NumpadWidget()
    : input{"<h1></h1>"},
      done_pixmap{":/icon/check_24dp_75FB4C_FILL0_wght400_GRAD0_opsz24.svg"},
      backspace_pixmap{
          ":/icon/backspace_24dp_EA3323_FILL1_wght400_GRAD0_opsz24.svg"}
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

        connect(&num_key.at(i), &RichTextButton::clicked,
                [this, i]()
                {
                    input_text.append(QString::number(i));
                    input.setText(QString("<h1>%1</h1>").arg(input_text));
                });
    }
    grid_layout.addWidget(&num_key.at(1), 1, 1);
    grid_layout.addWidget(&num_key.at(2), 1, 3);
    grid_layout.addWidget(&num_key.at(3), 1, 5);
    grid_layout.addWidget(&num_key.at(4), 3, 1);
    grid_layout.addWidget(&num_key.at(5), 3, 3);
    grid_layout.addWidget(&num_key.at(6), 3, 5);
    grid_layout.addWidget(&num_key.at(7), 5, 1);
    grid_layout.addWidget(&num_key.at(8), 5, 3);
    grid_layout.addWidget(&num_key.at(9), 5, 5);
    grid_layout.addWidget(&num_key.at(0), 7, 1);

    grid_layout.addWidget(&backspace_key, 7, 3);
    grid_layout.addWidget(&done_key, 7, 5);

    for (auto &spacer : spacers)
    {
        spacer.setText("<h1></h1>");
    }
    grid_layout.addWidget(&spacers.at(0), 0, 0);
    grid_layout.addWidget(&spacers.at(1), 2, 0);
    grid_layout.addWidget(&spacers.at(2), 4, 0);
    grid_layout.addWidget(&spacers.at(3), 6, 0);

    grid_layout.setColumnStretch(0, 1);
    grid_layout.setColumnStretch(1, 1);
    grid_layout.setColumnStretch(2, 1);
    grid_layout.setColumnStretch(3, 1);
    grid_layout.setColumnStretch(4, 1);
    grid_layout.setColumnStretch(5, 1);
    grid_layout.setColumnStretch(6, 1);

    backspace_key.setPixmap(backspace_pixmap);
    connect(&backspace_key, &RichTextButton::clicked,
            [this]()
            {
                input_text.chop(1);
                input.setText(QString("<h1>%1</h1>").arg(input_text));
            });

    done_key.setPixmap(done_pixmap);
    connect(&done_key, &RichTextButton::clicked,
            [this]()
            {
                switch (mode)
                {
                case Mode::pick_chapter_and_verse_1:
                    chapter = 1;
                    if (!input_text.isEmpty())
                    {
                        chapter =
                            std::clamp(input_text.toInt(), 1, max_chapter);
                    }
                    clear_input();
                    mode = Mode::pick_chapter_and_verse_2;
                    emit pick_chapter_and_verse_2(book, chapter);
                    break;
                case Mode::pick_chapter_and_verse_2:
                    verse = 1;
                    if (!input_text.isEmpty())
                    {
                        verse = std::clamp(input_text.toInt(), 1, max_verse);
                    }
                    emit chapter_and_verse_picked(book, chapter, verse);
                    break;
                case Mode::pick_chapter:
                    chapter = 1;
                    if (!input_text.isEmpty())
                    {
                        chapter =
                            std::clamp(input_text.toInt(), 1, max_chapter);
                    }
                    emit chapter_picked(chapter);
                    break;
                case Mode::pick_verse:
                    verse = 1;
                    if (!input_text.isEmpty())
                    {
                        verse = std::clamp(input_text.toInt(), 1, max_verse);
                    }
                    emit verse_picked(verse);
                    break;
                }
            });

    layout.addLayout(&grid_layout);
    layout.addStretch(1);
    setLayout(&layout);
    instance = this;
}

void NumpadWidget::set_book(const QString &book)
{
    NumpadWidget::book = book;
    max_chapter        = BookWidget::chapter(book);
    instance->prompt.setText(
        QString("<h1>%1 (1 to %2)</h1>").arg(book).arg(max_chapter));
}

void NumpadWidget::set_max_verse(int max_verse)
{
    this->max_verse = max_verse;
    prompt.setText(QString("<h1>%1 %2:(1 to %3)</h1>")
                       .arg(book)
                       .arg(chapter)
                       .arg(max_verse));
}

void NumpadWidget::set_chapter(int chapter) { this->chapter = chapter; }

void NumpadWidget::clear_input()
{
    input_text.clear();
    input.setText(QString("<h1>%1</h1>").arg(instance->input_text));
}

void NumpadWidget::set_mode(Mode mode) { this->mode = mode; }

void NumpadWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        switch (mode)
        {
        case Mode::pick_chapter_and_verse_1:
            emit go_back_from_pick_chapter_and_verse();
            break;
        case Mode::pick_chapter_and_verse_2:
            prompt.setText(
                QString("<h1>%1 (1 to %2)</h1>").arg(book).arg(max_chapter));
            clear_input();
            mode = Mode::pick_chapter_and_verse_1;
            break;
        case Mode::pick_chapter:
            emit go_back_from_pick_chapter();
            break;
        case Mode::pick_verse:
            emit go_back_from_pick_verse();
            break;
        }
        break;
    }
}