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
}

void BookWidget::load_ot()
{
    load(R"sql(
        SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Hebrew';
    )sql");
}

void BookWidget::load_nt()
{
    load(R"sql(
        SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Greek';
    )sql");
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

void BookWidget::load(const QString &sql)
{
    QSqlQuery query{sql};

    QString html;
    QString book;
    QString first_book;
    while (query.next())
    {
        book = query.value(0).toString();

        if (first_book.isNull())
        {
            first_book = book;
        }

        html.append(QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                        .arg(book));
    }
    setHtml(html);
    scrollToAnchor(first_book);
}