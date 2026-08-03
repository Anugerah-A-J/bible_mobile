#include "bible.h"

Bible::Bible()
{
    layout.addWidget(&home_widget);
    layout.addWidget(&book_widget);
    layout.addWidget(&numpad_widget);
    layout.addWidget(&verse_widget);
    setLayout(&layout);

    connect(&home_widget, &HomeWidget::goto_ot,
            [this]()
            {
                book_widget.show_ot();
                layout.setCurrentWidget(&book_widget);
            });
    connect(&home_widget, &HomeWidget::goto_nt,
            [this]()
            {
                book_widget.show_nt();
                layout.setCurrentWidget(&book_widget);
            });
    connect(&home_widget, &HomeWidget::button_height,
            [this](int height) { book_widget.set_button_height(height); });

    connect(&book_widget, &BookWidget::go_back,
            [this]() { layout.setCurrentWidget(&home_widget); });
    connect(&book_widget, &BookWidget::chosen,
            [this](const QString &book)
            {
                numpad_widget.set_book(book);
                layout.setCurrentWidget(&numpad_widget);
            });

    connect(&numpad_widget, &NumpadWidget::go_back,
            [this]() { layout.setCurrentWidget(&book_widget); });
    connect(&numpad_widget, &NumpadWidget::go_next,
            [this](const QString &book, int chapter, int verse)
            {
                verse_widget.show(book, chapter, verse);
                layout.setCurrentWidget(&verse_widget);
            });
}
