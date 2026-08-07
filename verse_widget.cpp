#include "verse_widget.h"

#include <QKeyEvent>
#include <QScrollBar>
#include <QScroller>
#include <QSqlQuery>

VerseWidget::VerseWidget()
{
    verticalScrollBar()->setDisabled(true);
    horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(viewport(), QScroller::LeftMouseButtonGesture);
}

void VerseWidget::load(const QString &book, int chapter, int scroll_to_verse)
{
    QSqlQuery query{QString(R"sql(
        SELECT "Book", "Chapter", "Verse", "Hdg", "Crossref", "Original", "Translit", "Parsing", "BSB", "footnotes"
        FROM "bsb"
        WHERE "Book" = '%1' AND "Chapter" = '%2';
    )sql")
                        .arg(book)
                        .arg(chapter)};

    QString html;
    QString prev_hdg;
    int prev_verse{0};
    while (query.next())
    {
        auto hdg{query.value(3).toString().trimmed()};
        if (hdg != prev_hdg)
        {
            html.append(QString(R"(
                <h1 align="center">%1</h1>
            )")
                            .arg(hdg));
            prev_hdg = hdg;
            html.append(QString(R"(
                <h2 align="center">%1</h2>
            )")
                            .arg(query.value(4).toString().trimmed()));
        }
        auto verse{query.value(2).toInt()};
        if (verse != prev_verse)
        {
            html.append(QString(R"(
                <h2 align="center">
                <a href="%1"></a>
                %1
                </h2>
            )")
                            .arg(verse));
            prev_verse = verse;
        }
        html.append(QString(R"(
             <table>
                <tr>
                    <td align="left" width="50%">
                        <h2>
                            %1<br>%2<br>%3
                        </h2>
                    </td>
                    <td width="50%">
                        <h2>
                            %4<br>%5
                        </h2>
                    </td>
                </tr>
            </table>
        )")
                        .arg(query.value(5).toString().trimmed())
                        .arg(query.value(6).toString().trimmed())
                        .arg(query.value(7).toString().trimmed())
                        .arg(query.value(8).toString().trimmed())
                        .arg(query.value(9).toString().trimmed()));
    }
    setHtml(html);
    scrollToAnchor(QString::number(scroll_to_verse));
}

void VerseWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        emit go_back();
        break;
    }
}