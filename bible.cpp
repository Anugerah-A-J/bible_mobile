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
    addWidget(&chapter_widget);
    // addWidget(&verse_widget);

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

    connect(&numpad_widget, &NumpadWidget::goto_verse_mode,
            [this]() { setCurrentWidget(&loading_label); });
    connect(&numpad_widget, &NumpadWidget::goto_verse_mode, &loader,
            &Loader::finding_max_verse);

    connect(&loader, &Loader::max_verse_found, this,
            &Bible::max_verse_found); // use lambda as slot doesnt work here

    connect(&numpad_widget, &NumpadWidget::go_next, this,
            [this](const QString &book, int chapter, int verse)
            {
                chapter_widget.prepare_for_loading(book, chapter, verse);
                setCurrentWidget(&loading_label);
            });
    connect(&numpad_widget, &NumpadWidget::go_next, &loader,
            &Loader::load_chapter);

    connect(&loader, &Loader::chapter_loaded, this,
            &Bible::chapter_loaded); // use lambda as slot doesnt work here

    connect(&chapter_widget, &ChapterWidget::choose_book,
            [this]() { setCurrentWidget(&book_widget); });

    connect(&chapter_widget, &ChapterWidget::choose_chapter,
            [this]() { setCurrentWidget(&numpad_widget); });

    connect(&chapter_widget, &ChapterWidget::go_back, this, &Bible::exit);

    connect(&chapter_widget, &ChapterWidget::go_to, &loader,
            &Loader::load_chapter);
    connect(&chapter_widget, &ChapterWidget::go_to,
            [this]() { setCurrentWidget(&loading_label); });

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

void Bible::chapter_loaded(const QString &content)
{
    chapter_widget.load(content);
    setCurrentWidget(&chapter_widget);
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