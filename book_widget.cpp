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
                         const std::vector<QString> &books)
{
    load(ot_content, nt_content, books);
    setHtml(ot_books_content);
}

void BookWidget::load_nt(const QString &ot_content, const QString &nt_content,
                         const std::vector<QString> &books)
{
    load(ot_content, nt_content, books);
    setHtml(nt_books_content);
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

void BookWidget::load(const QString &ot_content, const QString &nt_content,
                      const std::vector<QString> &books)
{
    if (ot_books_content.isEmpty())
    {
        ot_books_content = ot_content;
    }
    if (nt_books_content.isEmpty())
    {
        nt_books_content = nt_content;
    }
    if (!books.empty())
    {
        this->books = books;
    }
}