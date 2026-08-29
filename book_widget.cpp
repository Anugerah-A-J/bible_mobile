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

void BookWidget::load_ot(const QString &html, const std::vector<QString> &books)
{
    if (ot_books_html.isEmpty())
    {
        ot_books_html = html;
    }
    if (!books.empty())
    {
        this->books.insert(this->books.end(), books.begin(), books.end());
    }
    setHtml(ot_books_html);
}

void BookWidget::load_nt(const QString &html, const std::vector<QString> &books)
{
    if (nt_books_html.isEmpty())
    {
        nt_books_html = html;
    }
    if (!books.empty())
    {
        this->books.insert(this->books.end(), books.begin(), books.end());
    }
    setHtml(nt_books_html);
}

const std::vector<QString> &BookWidget::get_books() { return books; }

void BookWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        emit go_back();
        break;
    }
}