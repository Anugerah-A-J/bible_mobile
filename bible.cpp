#include "bible.h"

#include <QKeyEvent>
#include <QMessageBox>
#include <QWindow>

Bible::Bible()
    : loading_label{"<h1 align=\"center\">Loading...<h1>"},
      ever_set_contents_margin{false}
{
    titles.reserve(max_nav_stack_count);
    contents.reserve(max_nav_stack_count);
    vscrollbar_values.reserve(max_nav_stack_count);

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

    connect(&chapter_widget, &ChapterWidget::go_back, this,
            &Bible::push_nav_stack_2);

    connect(&chapter_widget, &ChapterWidget::go_to, &loader,
            &Loader::load_chapter);
    connect(&chapter_widget, &ChapterWidget::go_to,
            [this]()
            {
                setCurrentWidget(&loading_label);
                push_nav_stack_2();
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

void Bible::push_nav_stack_1(const QStringList &title, const QString &content)
{
    titles.emplace_back(title);
    contents.emplace_back(content);
}

void Bible::pop_nav_stack(const NavStackElement &nav_stack_element)
{
    contents.pop_back();
    titles.pop_back();
    if (!vscrollbar_values.empty())
    {
        // book_and_chapter_label.setText(
        //     QString("<h1 align=\"center\">%1 %2</h1>")
        //         .arg(books.back())
        //         .arg(chapters.back()));
        // text_browser.setHtml(contents.back());
        // text_browser.verticalScrollBar()->setValue(vscrollbar_values.back());
        // fill_trigger_vscrollbar_value();
        nav_stack_element.reload(titles.back(), contents.back(),
                                 vscrollbar_values.back());
        vscrollbar_values.pop_back();
    }
    else
    {
        exit();
    }
}

void Bible::push_nav_stack_2(int vscrollbar_value)
{
    if (contents.size() == max_nav_stack_count)
    {
        // QMessageBox msg_box{this};
        // msg_box.setText("Your history is full, back up!");
        // msg_box.exec();
        // return;
        titles.erase(titles.begin());
        contents.erase(contents.begin());
        vscrollbar_values.erase(vscrollbar_values.begin());
        NumpadWidget::set_book(titles.front().front());
    }
    vscrollbar_values.emplace_back(vscrollbar_value);
}