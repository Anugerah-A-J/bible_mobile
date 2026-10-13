#include "book_widget.h"

#include <QKeyEvent>
#include <QScrollBar>
#include <QScroller>

BookWidget::BookWidget() : title_bar{"<h1 align=\"center\">Books</h1>"}
{
    text_browser.verticalScrollBar()->setDisabled(true);
    text_browser.horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(text_browser.viewport(),
                           QScroller::LeftMouseButtonGesture);
    text_browser.setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    text_browser.setOpenLinks(false);

    layout.addWidget(&title_bar);
    layout.addWidget(&text_browser);
    setLayout(&layout);

    connect(&text_browser, &QTextBrowser::anchorClicked,
            [this](const QUrl &book) { emit book_chosen(book.toString()); });
}

void BookWidget::load(const QString &html, const std::vector<QString> &books,
                      const std::vector<int> &chapters)
{
    if (!html.isEmpty())
    {
        this->html = html;
    }
    if (!books.empty())
    {
        this->books = books;
    }
    if (!chapters.empty())
    {
        this->chapters = chapters;
    }
    text_browser.setHtml(this->html);
}

const std::vector<QString> &BookWidget::get_books() { return books; }

bool BookWidget::prev(QString &book, int &chapter)
{
    auto it{std::find(books.begin(), books.end(), book)};
    auto first_chapter{chapter == 1};
    if (it == books.begin() && first_chapter)
    {
        return false;
    }
    if (first_chapter)
    {
        --it;
        book    = *it;
        chapter = chapters.at(it - books.begin());
        return true;
    }
    else
    {
        chapter--;
        return true;
    }
}

bool BookWidget::next(QString &book, int &chapter)
{
    auto it{std::find(books.begin(), books.end(), book)};
    auto last_chapter{chapter == chapters.at(it - books.begin())};
    if (it == books.end() - 1 && last_chapter)
    {
        return false;
    }
    if (last_chapter)
    {
        ++it;
        book    = *it;
        chapter = 1;
        return true;
    }
    else
    {
        chapter++;
        return true;
    }
}

int BookWidget::chapter(const QString &book)
{
    auto it{std::find(books.begin(), books.end(), book)};
    return chapters.at(it - books.begin());
}

void BookWidget::scroll_to_book(const QString &book)
{
    text_browser.scrollToAnchor(book);
}

void BookWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        emit go_back();
        break;
    }
}