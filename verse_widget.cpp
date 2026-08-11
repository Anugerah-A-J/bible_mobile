#include "verse_widget.h"

#include <QKeyEvent>
#include <QRegularExpression>
#include <QScrollBar>
#include <QScroller>
#include <QSqlQuery>

VerseWidget::VerseWidget()
{
    text_browser.verticalScrollBar()->setDisabled(true);
    text_browser.horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(text_browser.viewport(),
                           QScroller::LeftMouseButtonGesture);
    text_browser.setTextInteractionFlags(Qt::LinksAccessibleByMouse);

    setLayout(&layout);
    layout.addWidget(&book_and_chapter_label);
    layout.addWidget(&verse_label);
    layout.addWidget(&text_browser);

    connect(text_browser.verticalScrollBar(), &QAbstractSlider::valueChanged,
            [this](int value)
            {
#ifndef USE_VECTOR
                if (value < trigger_vscrollbar_value && !verse_lag &&
                    current_verse != 1)
                {
                    verse_label.setText(QString(R"(
                        <p align="center" style="font-size:xx-large">
                            %1
                        </p>
                    )")
                                            .arg(current_verse - 1));
                    verse_lag = true;
                }
                else
                {
                    auto verse{text_browser.anchorAt(
                        {text_browser.viewport()->width() / 2, 0})};
                    qDebug() << verse;
                    if (!verse.isEmpty() &&
                        !verse.contains(':')) // not empty and not crossref
                    {
                        verse_label.setText(QString(R"(
                        <p align="center" style="font-size:xx-large">
                            %1
                        </p>
                    )")
                                                .arg(verse));
                        verse_label.show();
                        current_verse            = verse.toInt();
                        trigger_vscrollbar_value = value;
                        verse_lag                = false;
                    }
                }
#endif
            });
}

void VerseWidget::load(const QString &book, int chapter, int scroll_to_verse,
                       int max_verse)
{
    book_and_chapter_label.setText(
        QString("<h1 align=\"center\">%1 %2</h1>").arg(book).arg(chapter));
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
        hdg.replace(QRegularExpression("<p class=\\|hdg\\|>(.*)"),
                    "<h1 align=\"center\">\\1</h1>");
        hdg.replace(QRegularExpression("<p class=\\|subhdg\\|>(.*)"),
                    "<h2 align=\"center\">\\1</h2>");
        if (hdg != prev_hdg)
        {
            html.append(hdg);
            prev_hdg = hdg;
            auto crossref{query.value(4).toString().trimmed().split(", ")};
            for (auto &a : crossref)
            {
                a = QString("<a href=\"%1\">%1</a>").arg(a);
            }
            html.append(QString(R"(
                <p align="center" style="font-size:x-large">
                    %1
                </p>
            )")
                            .arg(crossref.join(", ")));
        }
        auto verse{query.value(2).toInt()};
        if (verse != prev_verse)
        {
#ifndef USE_VECTOR
            html.append(QString(R"(
                <p align="center" style="font-size:xx-large">
                    <a href="%1" name="%1" style="text-decoration:none">%1</a>
                </p>
            )")
                            .arg(verse));
#endif
            prev_verse = verse;
        }
        html.append(QString(R"(
             <table>
                <tr>
                    <td align="left" width="50%">
                        <span style="font-size:x-large">
                            %1
                        </span>
                        <br>
                        <span style="font-size:large; color:gray">
                            %2<br>%3
                        </span>
                    </td>
                    <td width="50%">
                        <span style="font-size:x-large">
                            %4
                        </span>
                        <br>
                        <span style="font-size:large; color:gray">
                            %5
                        </span>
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
    text_browser.setHtml(html);
    if (scroll_to_verse != 1)
    {
        text_browser.scrollToAnchor(QString::number(scroll_to_verse));
    }
    verse_label.hide();
#ifndef USE_VECTOR
    current_verse            = scroll_to_verse;
    trigger_vscrollbar_value = text_browser.verticalScrollBar()->value();
    verse_lag                = false;
#endif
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