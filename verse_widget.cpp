#include "verse_widget.h"
#include "book_widget.h"

#include <QAbstractTextDocumentLayout>
#include <QDesktopServices>
#include <QKeyEvent>
#include <QMessageBox>
#include <QRegularExpression>
#include <QScrollBar>
#include <QScroller>
#include <QSqlQuery>
#include <QTextBlock>

VerseWidget::VerseWidget()
{
    book_and_chapter_label_texts.reserve(max_history_count);
    htmls.reserve(max_history_count);
    vscrollbar_values.reserve(max_history_count);

    text_browser.verticalScrollBar()->setDisabled(true);
    text_browser.horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(text_browser.viewport(),
                           QScroller::LeftMouseButtonGesture);
    text_browser.setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    text_browser.setOpenLinks(false);

    setLayout(&layout);
    layout.addWidget(&book_and_chapter_label);
    layout.addWidget(&verse_label);
    layout.addWidget(&text_browser);

    connect(
        text_browser.verticalScrollBar(), &QAbstractSlider::valueChanged,
        [this](int value)
        {
            if (trigger_vscrollbar_value.empty())
            {
                return;
            }
            // qDebug() << QString("Vertical scroll bar value: %1").arg(value);
            auto upper{std::upper_bound(trigger_vscrollbar_value.begin(),
                                        trigger_vscrollbar_value.end(), value)};
            if (upper != trigger_vscrollbar_value.end())
            {
                verse_label.show();
                verse_label.setText(
                    QString(R"(
                        <p align="center" style="font-size:xx-large">
                            %1
                        </p>
                    )")
                        .arg(std::max(
                            1l, std::distance(trigger_vscrollbar_value.begin(),
                                              upper))));
            }
            else
            {
                verse_label.show();
                verse_label.setText(QString(R"(
                        <p align="center" style="font-size:xx-large">
                            %1
                        </p>
                    )")
                                        .arg(trigger_vscrollbar_value.size()));
            }
        });

    connect(&text_browser, &QTextBrowser::anchorClicked,
            [this](const QUrl &href)
            {
                auto href_str{href.toString()};
                if (href_str.contains("google"))
                {
                    qDebug() << QString("href: %1").arg(href_str);
                    QDesktopServices::openUrl(href);
                }
                else
                {
                    if (htmls.size() == max_history_count)
                    {
                        QMessageBox msg_box{this};
                        msg_box.setText("Your history is full, back up!");
                        msg_box.exec();
                        return;
                    }
                    vscrollbar_values.emplace_back(
                        text_browser.verticalScrollBar()->value());
                    book_and_chapter_label_texts.emplace_back(
                        book_and_chapter_label.text());
                    qDebug() << QString("href: %1").arg(href_str);
                    auto href_str_lst{href_str.split("/")};
                    auto book{href_str_lst[0]};
                    auto chapter{href_str_lst[1].toInt()};
                    auto verse{href_str_lst[2].toInt()};
                    int max_verse;
                    QSqlQuery query{QString(R"sql(
                        SELECT MAX("Verse") FROM "bsb" WHERE "Book" = '%1' AND "Chapter" = '%2';
                    )sql")
                                        .arg(book)
                                        .arg(chapter)};
                    while (query.next())
                    {
                        max_verse = query.value(0).toInt();
                    }
                    load(book, chapter, verse, max_verse);
                    fill_trigger_vscrollbar_value();
                }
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
                a = QString("<a href=\"%2\">%1</a>")
                        .arg(a)
                        .arg(a.replace(QRegularExpression(" +(\\d+):"),
                                       "/\\1/"));
                qDebug() << QString("a: %1").arg(a);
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
            html.append(QString(R"(
                <p align="center" style="font-size:xx-large">
                    <a name="%1"></a>
                    %1
                </p>
            )")
                            .arg(verse));
            prev_verse = verse;
        }
        html.append(QString(R"(
             <table>
                <tr>
                    <td align="left" width="50%">
                        <a href="https://www.google.com/search?q=%1+mean" style="font-size:x-large">
                            %1
                        </a>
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
                        .arg(to_footnote(query.value(9).toString().trimmed())));
    }
    text_browser.setHtml(html);
    htmls.emplace_back(html);
    trigger_vscrollbar_value.clear();
    trigger_vscrollbar_value.reserve(max_verse);
    if (scroll_to_verse != 1)
    {
        auto scroll_to_verse_str{QString::number(scroll_to_verse)};
        text_browser.scrollToAnchor(scroll_to_verse_str);
    }
    verse_label.hide();
}

void VerseWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        htmls.pop_back();
        if (!vscrollbar_values.empty())
        {
            text_browser.setHtml(htmls.back());
            text_browser.verticalScrollBar()->setValue(
                vscrollbar_values.back());
            book_and_chapter_label.setText(book_and_chapter_label_texts.back());

            fill_trigger_vscrollbar_value();

            vscrollbar_values.pop_back();
            book_and_chapter_label_texts.pop_back();
        }
        else
        {
            emit go_back();
        }
        break;
    }
}

void VerseWidget::fill_trigger_vscrollbar_value()
{
    auto doc{text_browser.document()};
    for (auto block{doc->begin()}; block.isValid(); block = block.next())
    {
        auto format{block.charFormat()};
        if (format.isAnchor() && !format.anchorNames().isEmpty())
        {
            assert(trigger_vscrollbar_value.size() !=
                   format.anchorNames()[0].toInt() - 1);
            auto emplaced{trigger_vscrollbar_value.emplace_back(
                rect_for_position(doc, block.position()).top())};
            // qDebug() << QString("Verse %1 vscrollbar value: %2")
            //                 .arg(trigger_vscrollbar_value.size())
            //                 .arg(emplaced);
            continue;
        }
        for (auto it{block.begin()}; !it.atEnd(); ++it)
        {
            auto fragment{it.fragment()};
            format = fragment.charFormat();
            if (format.isAnchor() && !format.anchorNames().isEmpty())
            {
                auto emplaced{trigger_vscrollbar_value.emplace_back(
                    rect_for_position(doc, fragment.position()).top())};
                // qDebug() << QString("Verse %1 vscrollbar value: %2")
                //                 .arg(trigger_vscrollbar_value.size())
                //                 .arg(emplaced);
            }
        }
    }
}

QRectF VerseWidget::rect_for_position(QTextDocument *doc, int position) const
{
    auto block{doc->findBlock(position)};
    if (!block.isValid())
    {
        // qDebug() << "!block.isValid()";
        return {};
    }
    // qDebug() << "block.isValid()";

    auto doc_layout{doc->documentLayout()};
    auto layout{block.layout()};
    auto layout_pos{doc_layout->blockBoundingRect(block).topLeft()}; //(0,)
    auto relative_pos{position - block.position()};
    // if (preedit_cursor != 0)
    {
        auto preedit_pos{layout->preeditAreaPosition()};
        if (relative_pos == preedit_pos)
        {
            // qDebug() << "relative_pos == preedit_pos";
            // relative_pos += preedit_cursor;
        }
        else if (relative_pos > preedit_pos)
        {
            // qDebug() << "relative_pos > preedit_pos";
            relative_pos += layout->preeditAreaText().size();
        }
    }
    auto line{layout->lineForTextPosition(relative_pos)};

    int cursor_width;
    {
        auto ok{false};
        cursor_width = doc_layout->property("cursorWidth").toInt(&ok);
        if (!ok)
        {
            cursor_width = 1;
        }
    }

    QRectF r;

    if (line.isValid())
    {
        qreal x{line.cursorToX(relative_pos)};
        qreal w{0};
        r = QRectF(layout_pos.x() + x, layout_pos.y() + line.y(),
                   cursor_width + w, line.height());
    }
    else
    {
        r = QRectF(layout_pos.x(), layout_pos.y(), cursor_width,
                   10); // #### correct height
    }

    return r;
}

void VerseWidget::showEvent(QShowEvent *event)
{
    fill_trigger_vscrollbar_value();
}

QString VerseWidget::to_footnote(const QString &raw_footnote) const
{
    if (raw_footnote.isEmpty())
    {
        return {};
    }
    QString footnote = raw_footnote;
    for (auto &book : BookWidget::get_books())
    {
        qDebug() << QString("book: %1").arg(book);
        footnote.replace(QRegularExpression(
                             QString("(%1) +(\\d+):(\\d+)(–?\\d*)").arg(book)),
                         "<a href=\"\\1/\\2/\\3\">\\1 \\2:\\3\\4</a>");
    }
    qDebug() << QString("footnote: %1").arg(footnote);
    return footnote;
}