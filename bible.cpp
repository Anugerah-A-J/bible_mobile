#include "bible.h"

#include <QKeyEvent>
#include <QMessageBox>

Bible::Bible() : loading_label{"<h1 align=\"center\">Loading...<h1>"}
{
    addWidget(&home_widget);
    addWidget(&book_widget);
    addWidget(&numpad_widget);
    addWidget(&verse_widget);
    addWidget(&loading_label);

    loader.moveToThread(&loader_thread);

    connect(&home_widget, &HomeWidget::goto_ot, this,
            &Bible::show_loading_label);
    connect(&home_widget, &HomeWidget::goto_ot, &loader,
            &Loader::load_ot_books);

    connect(&loader, &Loader::ot_books_loaded, this,
            &Bible::ot_books_loaded); // use lambda as slot doesnt work here

    connect(&home_widget, &HomeWidget::goto_nt, this,
            &Bible::show_loading_label);
    connect(&home_widget, &HomeWidget::goto_nt, &loader,
            &Loader::load_nt_books);

    connect(&loader, &Loader::nt_books_loaded, this,
            &Bible::nt_books_loaded); // use lambda as slot doesnt work here

    connect(&book_widget, &BookWidget::go_back,
            [this]() { setCurrentWidget(&home_widget); });

    connect(&book_widget, &QTextBrowser::anchorClicked,
            [this](const QUrl &book)
            {
                setCurrentWidget(&loading_label);
                numpad_widget.book = book.toString();
            });
    connect(&book_widget, &QTextBrowser::anchorClicked, &loader,
            &Loader::finding_max_chapter);

    connect(&loader, &Loader::max_chapter_found, this,
            &Bible::max_chapter_found); // use lambda as slot doesnt work here

    connect(&numpad_widget, &NumpadWidget::go_back,
            [this]() { setCurrentWidget(&book_widget); });

    connect(&numpad_widget, &NumpadWidget::goto_verse_mode, this,
            &Bible::show_loading_label);
    connect(&numpad_widget, &NumpadWidget::goto_verse_mode, &loader,
            &Loader::finding_max_verse);

    connect(&loader, &Loader::max_verse_found, this,
            &Bible::max_verse_found); // use lambda as slot doesnt work here

    connect(&numpad_widget, &NumpadWidget::go_next, this,
            &Bible::show_loading_label);
    connect(&numpad_widget, &NumpadWidget::go_next, &loader,
            &Loader::load_verses_1);

    connect(&loader, &Loader::verses_loaded, this,
            &Bible::verses_loaded); // use lambda as slot doesnt work here

    connect(&verse_widget, &VerseWidget::go_back,
            [this]() { setCurrentWidget(&numpad_widget); });

    connect(&verse_widget, &VerseWidget::go_to, &loader,
            &Loader::load_verses_2);
    connect(&verse_widget, &VerseWidget::go_to, this,
            &Bible::show_loading_label);

    loader_thread.start();
}

Bible::~Bible()
{
    loader_thread.quit();
    loader_thread.wait();
}

void Bible::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        QMessageBox msg_box{this};
        msg_box.setText("Exit?");
        msg_box.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        msg_box.setDefaultButton(QMessageBox::Yes);
        switch (msg_box.exec())
        {
        case QMessageBox::Yes:
            QCoreApplication::quit();
            break;
        }
        break;
    }
}

void Bible::show_loading_label() { setCurrentWidget(&loading_label); }

void Bible::ot_books_loaded(const QString &content,
                            const std::vector<QString> &books)
{
    book_widget.load_ot(content, books);
    setCurrentWidget(&book_widget);
}

void Bible::nt_books_loaded(const QString &content,
                            const std::vector<QString> &books)
{
    book_widget.load_nt(content, books);
    setCurrentWidget(&book_widget);
}

void Bible::max_chapter_found(int max_chapter)
{
    numpad_widget.set_max_chapter(max_chapter);
    setCurrentWidget(&numpad_widget);
}

void Bible::max_verse_found(int max_verse)
{
    numpad_widget.set_max_verse(max_verse);
    setCurrentWidget(&numpad_widget);
}

void Bible::verses_loaded(const QString &book_and_chapter_text,
                          const QString &content, int scroll_to_verse,
                          int max_verse)
{
    verse_widget.load(book_and_chapter_text, content, scroll_to_verse,
                      max_verse);
    setCurrentWidget(&verse_widget);
}