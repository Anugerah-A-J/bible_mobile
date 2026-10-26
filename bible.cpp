#include "bible.h"

#include <QKeyEvent>
#include <QMessageBox>
#include <QRegularExpression>
#include <QWindow>

Bible::Bible()
    : loading_label{"<h1 align=\"center\">Loading...<h1>"},
      ever_set_contents_margin{false}, ever_show_chapter_widget{false}
{
    titles.reserve(max_nav_stack_count);
    htmls.reserve(max_nav_stack_count);
    vscrollbar_values.reserve(max_nav_stack_count);
    nav_stacked_widgets.reserve(max_nav_stack_count);

    addWidget(&loading_label);
    addWidget(&book_widget);
    addWidget(&numpad_widget);
    addWidget(&chapter_widget);
    addWidget(&verse_widget);
    addWidget(&word_widget);

    loader.moveToThread(&loader_thread);

    connect(&loader, &Loader::books_loaded, this,
            &Bible::books_loaded); // use lambda as slot doesnt work here

    connect(&book_widget, &BookWidget::go_back,
            [this]()
            {
                if (!ever_show_chapter_widget)
                {
                    exit();
                }
                else
                {
                    setCurrentWidget(&chapter_widget);
                }
            });

    connect(&book_widget, &BookWidget::book_chosen,
            [this](const QString &book)
            {
                numpad_widget.set_book(book);
                numpad_widget.clear_input();
                numpad_widget.set_mode(
                    NumpadWidget::Mode::pick_chapter_and_verse_1);
                setCurrentWidget(&numpad_widget);
            });

    connect(&numpad_widget, &NumpadWidget::go_back_from_pick_chapter_and_verse,
            [this]() { setCurrentWidget(&book_widget); });
    connect(&numpad_widget, &NumpadWidget::go_back_from_pick_chapter,
            [this]() { setCurrentWidget(&chapter_widget); });
    connect(&numpad_widget, &NumpadWidget::go_back_from_pick_verse,
            [this]() { setCurrentWidget(&chapter_widget); });

    connect(&numpad_widget, &NumpadWidget::pick_chapter_and_verse_2,
            [this]() { setCurrentWidget(&loading_label); });
    connect(&numpad_widget, &NumpadWidget::pick_chapter_and_verse_2, &loader,
            &Loader::finding_max_verse);

    connect(&loader, &Loader::max_verse_found, this,
            &Bible::max_verse_found); // use lambda as slot doesnt work here

    connect(&numpad_widget, &NumpadWidget::chapter_and_verse_picked, this,
            [this](const QString &book, int chapter, int verse)
            {
                setCurrentWidget(&loading_label);
                if (ever_show_chapter_widget)
                {
                    push_nav_stack(chapter_widget);
                }
                chapter_widget.prepare_for_loading(book, chapter, verse);
                ever_show_chapter_widget = true;
            });
    connect(&numpad_widget, &NumpadWidget::chapter_and_verse_picked, &loader,
            &Loader::load_chapter);

    connect(
        &numpad_widget, &NumpadWidget::chapter_picked, [this](int chapter)
        { emit chapter_widget.go_to(chapter_widget.get_book(), chapter, 1); });

    connect(&numpad_widget, &NumpadWidget::verse_picked,
            [this](int verse)
            {
                chapter_widget.scroll_to(verse);
                setCurrentWidget(&chapter_widget);
            });

    connect(&loader, &Loader::chapter_loaded, this,
            &Bible::chapter_loaded); // use lambda as slot doesnt work here

    connect(&chapter_widget, &ChapterWidget::change_book,
            [this](const QString &current_book)
            {
                book_widget.scroll_to_book(current_book);
                setCurrentWidget(&book_widget);
            });

    connect(&chapter_widget, &ChapterWidget::change_chapter,
            [this](const QString &current_book)
            {
                numpad_widget.set_book(current_book);
                numpad_widget.clear_input();
                numpad_widget.set_mode(NumpadWidget::Mode::pick_chapter);
                setCurrentWidget(&numpad_widget);
            });

    connect(
        &chapter_widget, &ChapterWidget::change_verse,
        [this](const QString &current_book, int current_chapter, int max_verse)
        {
            numpad_widget.set_book(current_book);
            numpad_widget.set_chapter(current_chapter);
            numpad_widget.set_max_verse(max_verse);
            numpad_widget.clear_input();
            numpad_widget.set_mode(NumpadWidget::Mode::pick_verse);
            setCurrentWidget(&numpad_widget);
        });

    connect(&chapter_widget, &ChapterWidget::go_back, this,
            &Bible::pop_nav_stack);

    connect(&chapter_widget, &ChapterWidget::go_to, &loader,
            &Loader::load_chapter);
    connect(&chapter_widget, &ChapterWidget::go_to,
            [this](const QString &book, int chapter, int scroll_to_verse)
            {
                setCurrentWidget(&loading_label);
                push_nav_stack(chapter_widget);
                chapter_widget.prepare_for_loading(book, chapter,
                                                   scroll_to_verse);
            });

    connect(&chapter_widget, &ChapterWidget::load_verse, &loader,
            &Loader::load_verse);
    connect(&chapter_widget, &ChapterWidget::load_verse,
            [this](const QString &book, int chapter, int verse)
            {
                setCurrentWidget(&loading_label);
                push_nav_stack(chapter_widget);
                verse_widget.prepare_for_loading(book, chapter, verse);
            });

    connect(&loader, &Loader::verse_loaded, this,
            &Bible::verse_loaded); // use lambda as slot doesnt work here

    connect(&verse_widget, &VerseWidget::go_back, this, &Bible::pop_nav_stack);

    connect(&verse_widget, &VerseWidget::go_to, &loader, &Loader::load_word);
    connect(&verse_widget, &VerseWidget::go_to,
            [this]()
            {
                setCurrentWidget(&loading_label);
                push_nav_stack(verse_widget);
            });

    connect(&loader, &Loader::word_loaded, this,
            &Bible::word_loaded); // use lambda as slot doesnt work here

    connect(&word_widget, &WordWidget::go_back, this, &Bible::pop_nav_stack);

    connect(&word_widget, &WordWidget::go_to, &loader, &Loader::load_chapter);
    connect(&word_widget, &WordWidget::go_to,
            [this](const QString &book, int chapter, int scroll_to_verse)
            {
                setCurrentWidget(&loading_label);
                push_nav_stack(word_widget);
                chapter_widget.prepare_for_loading(book, chapter,
                                                   scroll_to_verse);
            });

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
    // switch (event->key())
    // {
    // case Qt::Key_Back:
    //     exit();
    //     break;
    // }
}

void Bible::showEvent(QShowEvent *event)
{
    set_contents_margin();
    currentWidget()->setFocus();
}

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

void Bible::books_loaded(const QString &html, const std::vector<QString> &books,
                         const std::vector<int> &chapters)
{
    book_widget.load(html, books, chapters);
    setCurrentWidget(&book_widget);
}

void Bible::max_verse_found(int max_verse)
{
    numpad_widget.set_max_verse(max_verse);
    setCurrentWidget(&numpad_widget);
}

void Bible::chapter_loaded(const QString &html, int max_verse)
{
    chapter_widget.load(html, max_verse);
    setCurrentWidget(&chapter_widget);
}

void Bible::verse_loaded(const QString &html)
{
    verse_widget.load(html);
    setCurrentWidget(&verse_widget);
}

void Bible::word_loaded(const QString &title, const QString &html)
{
    word_widget.load(title, html);
    setCurrentWidget(&word_widget);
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

void Bible::push_nav_stack(NavStackedWidget &nav_stacked_widget)
{
    if (htmls.size() == max_nav_stack_count)
    {
        // QMessageBox msg_box{this};
        // msg_box.setText("Your history is full, back up!");
        // msg_box.exec();
        // return;
        titles.erase(titles.begin());
        htmls.erase(htmls.begin());
        vscrollbar_values.erase(vscrollbar_values.begin());
        nav_stacked_widgets.erase(nav_stacked_widgets.begin());
        NumpadWidget::set_book(
            titles.front()
                .front()); // no problem because moving to numpad_widget only
                           // possible when in chapter_widget
    }
    titles.emplace_back(nav_stacked_widget.titles());
    htmls.emplace_back(nav_stacked_widget.html());
    vscrollbar_values.emplace_back(nav_stacked_widget.vscrollbar_value());
    nav_stacked_widgets.emplace_back(&nav_stacked_widget);
}

void Bible::pop_nav_stack()
{
    if (!htmls.empty())
    {
        nav_stacked_widgets.back()->reload(titles.back(), htmls.back(),
                                           vscrollbar_values.back());
        setCurrentWidget(nav_stacked_widgets.back());
        titles.pop_back();
        htmls.pop_back();
        vscrollbar_values.pop_back();
        nav_stacked_widgets.pop_back();
    }
    else
    {
        exit();
    }
}