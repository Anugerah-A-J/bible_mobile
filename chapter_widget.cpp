#include "chapter_widget.h"
#include "book_widget.h"
// #include "numpad_widget.h"

#include <QAbstractTextDocumentLayout>
#include <QDesktopServices>
#include <QKeyEvent>
#include <QRegularExpression>
#include <QScrollBar>
#include <QScroller>
#include <QSqlQuery>
#include <QTextBlock>

ChapterWidget::ChapterWidget()
    : prev_pixmap{
          ":/icon/arrow_back_24dp_CCCCCC_FILL0_wght400_GRAD0_opsz24.svg"},
      next_pixmap{
          ":/icon/arrow_forward_24dp_CCCCCC_FILL0_wght400_GRAD0_opsz24.svg"},
      scroll_to_pixmap{
          ":/icon/my_location_24dp_CCCCCC_FILL1_wght400_GRAD0_opsz24.svg"}
{
    // hdg_label.setWordWrap(true);
    for (auto &dummy : dummies)
    {
        dummy.setText("<h1></h1>");
    }
    text_browser.verticalScrollBar()->setDisabled(true);
    text_browser.horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(text_browser.viewport(),
                           QScroller::LeftMouseButtonGesture);
    text_browser.setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    text_browser.setOpenLinks(false);
    // connect(text_browser.verticalScrollBar(), &QAbstractSlider::valueChanged,
    //         [this](int value)
    //         {
    //             if (hdg_vscrollbar_values.empty())
    //             {
    //                 return;
    //             }

    //             auto upper{std::upper_bound(hdg_vscrollbar_values.begin(),
    //                                         hdg_vscrollbar_values.end(),
    //                                         value)};
    //             if (upper != hdg_vscrollbar_values.end())
    //             {
    //                 auto i{std::distance(hdg_vscrollbar_values.begin(),
    //                 upper)}; if (i == 0)
    //                 {
    //                     hdg_label.hide();
    //                     return;
    //                 }
    //                 hdg_label.setText(hdg.at(i - 1));
    //                 hdg_label.show();
    //             }
    //             else
    //             {
    //                 hdg_label.setText(hdg.back());
    //                 hdg_label.show();
    //             }
    //         });
    connect(&text_browser, &QTextBrowser::anchorClicked,
            [this](const QUrl &href)
            {
                auto href_str{href.toString()};
                // qDebug() << QString("link clicked: %1").arg(href_str);
                if (href_str.contains("translation"))
                {
                    auto href_str_lst{href_str.split("/")};
                    auto book{href_str_lst[1]};
                    auto chapter{href_str_lst[2].toInt()};
                    auto verse{href_str_lst[3].toInt()};
                    emit load_verse(book, chapter, verse);
                }
                else
                {
                    auto href_str_lst{href_str.split("/")};

                    auto book{href_str_lst[0]};
                    auto chapter{href_str_lst[1]};
                    chapter.remove(QRegularExpression("–.*"));

                    if (href_str_lst.size() == 3)
                    {
                        auto verse{href_str_lst[2]};
                        verse.remove(QRegularExpression("–.*"));
                        emit go_to(book, chapter.toInt(), verse.toInt());
                        // qDebug() << QString("go_to(%1, %2, %3)")
                        //                 .arg(book)
                        //                 .arg(chapter)
                        //                 .arg(verse);
                    }
                    else
                    {
                        emit go_to(book, chapter.toInt(), 1);
                        // qDebug() << QString("go_to(%1, %2, %3)")
                        //                 .arg(book)
                        //                 .arg(chapter)
                        //                 .arg(1);
                    }
                }
            });

    connect(&book_button, &RichTextButton::clicked,
            [this]() { emit change_book(book); });

    connect(&chapter_button, &RichTextButton::clicked,
            [this]() { emit change_chapter(book); });

    prev_button.setPixmap(prev_pixmap);
    connect(&prev_button, &RichTextButton::clicked,
            [this]()
            {
                auto book{this->book};
                auto chapter{this->chapter.toInt()};
                if (BookWidget::prev(book, chapter))
                {
                    emit go_to(book, chapter, 1);
                }
            });
    scroll_to_button.setPixmap(scroll_to_pixmap);
    connect(&scroll_to_button, &RichTextButton::clicked,
            [this]() { emit change_verse(book, chapter.toInt(), max_verse); });
    next_button.setPixmap(next_pixmap);
    connect(&next_button, &RichTextButton::clicked,
            [this]()
            {
                auto book{this->book};
                auto chapter{this->chapter.toInt()};
                if (BookWidget::next(book, chapter))
                {
                    emit go_to(book, chapter, 1);
                }
            });

    top_hbox_layout.addWidget(&book_button);
    top_hbox_layout.addWidget(&chapter_button);

    bottom_hbox_layout.addWidget(&prev_button, 1);
    bottom_hbox_layout.addWidget(&dummies.front());
    bottom_hbox_layout.addWidget(&scroll_to_button, 1);
    bottom_hbox_layout.addWidget(&dummies.back());
    bottom_hbox_layout.addWidget(&next_button, 1);

    layout.addLayout(&top_hbox_layout);
    // layout.addWidget(&hdg_label);
    layout.addWidget(&text_browser);
    layout.addLayout(&bottom_hbox_layout);
    setLayout(&layout);
}

void ChapterWidget::prepare_for_loading(const QString &book, int chapter,
                                        int scroll_to_verse)
{
    this->scroll_to_verse = scroll_to_verse;
    book_button.setText(QString("<h1 align=\"center\">%1</h1>").arg(book));
    chapter_button.setText(
        QString("<h1 align=\"center\">%1</h1>").arg(chapter));
    this->book    = book;
    this->chapter = QString::number(chapter);
}

void ChapterWidget::load(const QString &html, int max_verse)
{
    this->max_verse = max_verse;
    current_html    = html;
    text_browser.setHtml(html);
    if (scroll_to_verse != 1)
    {
        auto scroll_to_verse_str{QString::number(scroll_to_verse)};
        text_browser.scrollToAnchor(scroll_to_verse_str);
    }
    // hdg.clear();
    // hdg_vscrollbar_values.clear();
    // hdg_label.hide();
}

void ChapterWidget::reload(const QStringList &titles, const QString &html,
                           int vscrollbar_value)
{
    book_button.setText(titles.at(0));
    chapter_button.setText(titles.at(1));
    current_html = html;
    text_browser.setHtml(html);
    text_browser.verticalScrollBar()->setValue(vscrollbar_value);
    // hdg.clear();
    // hdg_vscrollbar_values.clear();
    // hdg_label.hide();
    book      = book_button.text().remove(QRegularExpression("<[^>]*>"));
    chapter   = chapter_button.text().remove(QRegularExpression("<[^>]*>"));
    max_verse = titles.at(2).toInt();
}

QStringList ChapterWidget::titles() const
{
    return {book_button.text(), chapter_button.text(),
            QString::number(max_verse)};
}

QString ChapterWidget::html() const { return current_html; }

int ChapterWidget::vscrollbar_value() const
{
    return text_browser.verticalScrollBar()->value();
}

QString ChapterWidget::get_book() const { return book; }

QString ChapterWidget::get_chapter() const { return chapter; }

void ChapterWidget::scroll_to(int verse)
{
    text_browser.scrollToAnchor(QString::number(verse));
}

void ChapterWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        emit go_back();
        break;
    }
}

// void ChapterWidget::fill_trigger_vscrollbar_value()
// {
//     auto doc{text_browser.document()};
//     for (auto block{doc->begin()}; block.isValid(); block = block.next())
//     {
//         auto format{block.charFormat()};
//         if (format.isAnchor() && !format.anchorNames().isEmpty())
//         {
//             auto anchor_name{format.anchorNames().front()};
//             if (!anchor_name.front().isNumber())
//             {
//                 anchor_name
//                     .replace(QRegularExpression("subhdg(.*)"),
//                              "<h2 align=\"center\">\\1</h2>")
//                     .replace(QRegularExpression("hdg(.*)"),
//                              "<h1 align=\"center\">\\1</h1>");
//                 hdg.emplace_back(anchor_name);
//                 auto emplaced{hdg_vscrollbar_values.emplace_back(
//                     rect_for_position(doc, block.position()).top())};
//                 // qDebug() << QString("%1 at
//                 // %2").arg(anchor_name).arg(emplaced);
//             }
//             continue;
//         }
//         for (auto it{block.begin()}; !it.atEnd(); ++it)
//         {
//             auto fragment{it.fragment()};
//             format = fragment.charFormat();
//             if (format.isAnchor() && !format.anchorNames().isEmpty())
//             {
//                 auto anchor_name{format.anchorNames().front()};
//                 if (!anchor_name.front().isNumber())
//                 {
//                     anchor_name
//                         .replace(QRegularExpression("subhdg(.*)"),
//                                  "<h2 align=\"center\">\\1</h2>")
//                         .replace(QRegularExpression("hdg(.*)"),
//                                  "<h1 align=\"center\">\\1</h1>");
//                     hdg.emplace_back(anchor_name);
//                     auto emplaced{hdg_vscrollbar_values.emplace_back(
//                         rect_for_position(doc, fragment.position()).top())};
//                     // qDebug()
//                     //     << QString("%1 at
//                     //     %2").arg(anchor_name).arg(emplaced);
//                 }
//             }
//         }
//     }
// }

// QRectF ChapterWidget::rect_for_position(QTextDocument *doc, int position)
// const
// {
//     auto block{doc->findBlock(position)};
//     if (!block.isValid())
//     {
//         // qDebug() << "!block.isValid()";
//         return {};
//     }
//     // qDebug() << "block.isValid()";

//     auto doc_layout{doc->documentLayout()};
//     auto layout{block.layout()};
//     auto layout_pos{doc_layout->blockBoundingRect(block).topLeft()}; //(0,)
//     auto relative_pos{position - block.position()};
//     // if (preedit_cursor != 0)
//     {
//         auto preedit_pos{layout->preeditAreaPosition()};
//         if (relative_pos == preedit_pos)
//         {
//             // qDebug() << "relative_pos == preedit_pos";
//             // relative_pos += preedit_cursor;
//         }
//         else if (relative_pos > preedit_pos)
//         {
//             // qDebug() << "relative_pos > preedit_pos";
//             relative_pos += layout->preeditAreaText().size();
//         }
//     }
//     auto line{layout->lineForTextPosition(relative_pos)};

//     int cursor_width;
//     {
//         auto ok{false};
//         cursor_width = doc_layout->property("cursorWidth").toInt(&ok);
//         if (!ok)
//         {
//             cursor_width = 1;
//         }
//     }

//     QRectF r;

//     if (line.isValid())
//     {
//         qreal x{line.cursorToX(relative_pos)};
//         qreal w{0};
//         r = QRectF(layout_pos.x() + x, layout_pos.y() + line.y(),
//                    cursor_width + w, line.height());
//     }
//     else
//     {
//         r = QRectF(layout_pos.x(), layout_pos.y(), cursor_width,
//                    10); // #### correct height
//     }

//     return r;
// }

// void ChapterWidget::showEvent(QShowEvent *event)
// {
//     fill_trigger_vscrollbar_value();
// }