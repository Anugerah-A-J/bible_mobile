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

void BookWidget::load_ot(QSqlQuery &query)
{
    if (ot_books_html.isEmpty())
    {
        QString ot_book;
        while (query.next())
        {
            ot_book = query.value(0).toString();
            books.emplace_back(ot_book);
            ot_books_html.append(
                QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                    .arg(ot_book));
        }
    }
    setHtml(ot_books_html);
}

void BookWidget::load_nt(QSqlQuery &query)
{
    if (nt_books_html.isEmpty())
    {
        QString nt_book;
        while (query.next())
        {
            nt_book = query.value(0).toString();
            books.emplace_back(nt_book);
            nt_books_html.append(
                QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                    .arg(nt_book));
        }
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