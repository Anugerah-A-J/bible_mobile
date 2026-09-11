#include "bible.h"

#include <QKeyEvent>
#include <QMessageBox>
#include <QWindow>

Bible::Bible()
    : loading_label{"<h1 align=\"center\">Loading...<h1>"},
      ever_set_contents_margin{false}
{
    addWidget(&loading_label);
    addWidget(&book_widget);
    addWidget(&numpad_widget);
    addWidget(&verse_widget);

    loader.moveToThread(&loader_thread);

    connect(&loader, &Loader::books_loaded, this,
            &Bible::books_loaded); // use lambda as slot doesnt work here

    connect(&book_widget, &BookWidget::go_back, this, &Bible::exit);

    connect(&book_widget, &BookWidget::book_chosen,
            [this](const QString &book)
            {
                numpad_widget.set_book(book);
                setCurrentWidget(&numpad_widget);
            });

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

    connect(&verse_widget, &VerseWidget::go_back, this, &Bible::exit);

    connect(&verse_widget, &VerseWidget::go_to, &loader,
            &Loader::load_verses_2);
    connect(&verse_widget, &VerseWidget::go_to, this,
            &Bible::show_loading_label);

    connect(&loader_thread, &QThread::started, &loader, &Loader::load_books);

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
        exit();
        break;
    }
}

void Bible::showEvent(QShowEvent *event) { set_contents_margin(); }

void Bible::set_contents_margin()
{
    if (ever_set_contents_margin)
    {
        return;
    }
    auto window_handle{windowHandle()};
    setContentsMargins(window_handle->safeAreaMargins());
    connect(window_handle, &QWindow::safeAreaMarginsChanged,
            [this](QMargins margins) { setContentsMargins(margins); });
    ever_set_contents_margin = true;
}

void Bible::show_loading_label() { setCurrentWidget(&loading_label); }

void Bible::books_loaded(const QString &content,
                         const std::vector<QString> &books,
                         const std::vector<int> &chapters)
{
    book_widget.load(content, books, chapters);
    setCurrentWidget(&book_widget);
}

void Bible::max_verse_found(int max_verse)
{
    numpad_widget.set_max_verse(max_verse);
    setCurrentWidget(&numpad_widget);
}

void Bible::verses_loaded(const QString &book, int chapter,
                          const QString &content, int scroll_to_verse,
                          int max_verse)
{
    verse_widget.load(book, chapter, content, scroll_to_verse, max_verse);
    setCurrentWidget(&verse_widget);
}

void Bible::exit()
{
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
}