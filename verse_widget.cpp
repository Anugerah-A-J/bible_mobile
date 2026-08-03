#include "verse_widget.h"

#include <QScroller>
#include <QSqlQuery>

VerseWidget::VerseWidget() : shown_word_count{0}
{
    widget.setLayout(&widget_layout);
    setWidget(&widget);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // setStyleSheet("border: 1px solid red;");
    QScroller::grabGesture(viewport(), QScroller::LeftMouseButtonGesture);
}

void VerseWidget::show(const QString &book, int chapter, int verse)
{
    QSqlQuery query{QString(R"sql(
        SELECT "Book", "Chapter", "Verse", "Hdg", "Crossref", "Original", "Translit", "Parsing", "BSB", "footnotes"
        FROM "bsb"
        WHERE "Book" = '%1' AND "Chapter" = '%2';
    )sql")
                        .arg(book)
                        .arg(chapter)};

    QString prev_hdg;
    int i{0};
    while (query.next())
    {
        auto hdg{query.value(3).toString()};
        if (hdg != prev_hdg)
        {
            insert_or_override(i, hdg);
            i++;
            prev_hdg = hdg;
        }
        i++;
    }
}