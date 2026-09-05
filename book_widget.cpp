#include "book_widget.h"

#include <QKeyEvent>
#include <QScrollBar>
#include <QScroller>

BookWidget::BookWidget()
{
    verticalScrollBar()->setDisabled(true);
    horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(viewport(), QScroller::LeftMouseButtonGesture);
    setOpenLinks(false);
}

void BookWidget::load_ot(const QString &ot_content, const QString &nt_content,
                         const std::vector<QString> &books,
                         const std::vector<int> &chapters)
{
    load(ot_content, nt_content, books, chapters);
    setHtml(this->ot_content);
}

void BookWidget::load_nt(const QString &ot_content, const QString &nt_content,
                         const std::vector<QString> &books,
                         const std::vector<int> &chapters)
{
    load(ot_content, nt_content, books, chapters);
    setHtml(this->nt_content);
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

void BookWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        emit go_back();
        break;
    }
}

void BookWidget::load(const QString &ot_content, const QString &nt_content,
                      const std::vector<QString> &books,
                      const std::vector<int> &chapters)
{
    if (!ot_content.isEmpty())
    {
        this->ot_content = ot_content;
    }
    if (!nt_content.isEmpty())
    {
        this->nt_content = nt_content;
    }
    if (!books.empty())
    {
        this->books = books;
    }
    if (!chapters.empty())
    {
        this->chapters = chapters;
    }
}