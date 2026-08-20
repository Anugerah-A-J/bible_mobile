#include "book_widget.h"

#include <QKeyEvent>
#include <QScrollBar>
#include <QScroller>
#include <QSqlQuery>

BookWidget::BookWidget()
{
    verticalScrollBar()->setDisabled(true);
    horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(viewport(), QScroller::LeftMouseButtonGesture);
    setOpenLinks(false);

    if (ot_books_html.isEmpty())
    {
        QSqlQuery query{R"sql(
            SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Hebrew';
        )sql"};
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

    if (nt_books_html.isEmpty())
    {
        QSqlQuery query{R"sql(
            SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Greek';
        )sql"};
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
}

void BookWidget::load_ot() { setHtml(ot_books_html); }

void BookWidget::load_nt() { setHtml(nt_books_html); }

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