#include "chapter_widget.h"
#include "book_widget.h"
#include "numpad_widget.h"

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
      dummy{"<h1></h1>"}
{
    // books.reserve(max_history_count);
    // chapters.reserve(max_history_count);
    // contents.reserve(max_history_count);
    // vscrollbar_values.reserve(max_history_count);

    text_browser.verticalScrollBar()->setDisabled(true);
    text_browser.horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(text_browser.viewport(),
                           QScroller::LeftMouseButtonGesture);
    text_browser.setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    text_browser.setOpenLinks(false);
    // connect(
    //     text_browser.verticalScrollBar(), &QAbstractSlider::valueChanged,
    //     [this](int value)
    //     {
    //         if (trigger_vscrollbar_value.empty())
    //         {
    //             return;
    //         }
    //         // qDebug() << QString("Vertical scroll bar value:
    //         %1").arg(value); auto
    //         upper{std::upper_bound(trigger_vscrollbar_value.begin(),
    //                                     trigger_vscrollbar_value.end(),
    //                                     value)};
    //         if (upper != trigger_vscrollbar_value.end())
    //         {
    //             verse_label.show();
    //             verse_label.setText(
    //                 QString(R"(
    //                     <p align="center" style="font-size:xx-large">
    //                         %1
    //                     </p>
    //                 )")
    //                     .arg(std::max(
    //                         1l,
    //                         std::distance(trigger_vscrollbar_value.begin(),
    //                                           upper))));
    //         }
    //         else
    //         {
    //             verse_label.show();
    //             verse_label.setText(QString(R"(
    //                     <p align="center" style="font-size:xx-large">
    //                         %1
    //                     </p>
    //                 )")
    //                                     .arg(trigger_vscrollbar_value.size()));
    //         }
    //     });
    connect(&text_browser, &QTextBrowser::anchorClicked,
            [this](const QUrl &href)
            {
                auto href_str{href.toString()};
                qDebug() << QString("link clicked: %1").arg(href_str);
                if (href_str.contains("google"))
                {
                    QDesktopServices::openUrl(href);
                }
                else
                {
                    // stack();
                    auto href_str_lst{href_str.split("/")};

                    auto book{href_str_lst[0]};
                    auto chapter{href_str_lst[1]};
                    chapter.replace(QRegularExpression("–.*"), "");

                    if (href_str_lst.size() == 3)
                    {
                        auto verse{href_str_lst[2]};
                        verse.replace(QRegularExpression("–.*"), "");
                        emit go_to(book, chapter.toInt(), verse.toInt());
                        qDebug() << QString("go_to(%1, %2, %3)")
                                        .arg(book)
                                        .arg(chapter)
                                        .arg(verse);
                    }
                    else
                    {
                        emit go_to(book, chapter.toInt(), 1);
                        qDebug() << QString("go_to(%1, %2, %3)")
                                        .arg(book)
                                        .arg(chapter)
                                        .arg(1);
                    }
                }
            });

    prev_button.setPixmap(prev_pixmap);
    connect(&prev_button, &RichTextButton::clicked,
            [this]()
            {
                // auto book{books.back()};
                // auto chapter{chapters.back()};
                // if (BookWidget::prev(book, chapter))
                // {
                //     stack();
                //     emit go_to(book, chapter, 1);
                // }
            });
    next_button.setPixmap(next_pixmap);
    connect(&next_button, &RichTextButton::clicked,
            [this]()
            {
                // auto book{books.back()};
                // auto chapter{chapters.back()};
                // if (BookWidget::next(book, chapter))
                // {
                //     stack();
                //     emit go_to(book, chapter, 1);
                // }
            });

    hbox_layout.addWidget(&prev_button, 1);
    hbox_layout.addWidget(&dummy);
    hbox_layout.addWidget(&next_button, 1);

    layout.addWidget(&book_and_chapter_label);
    layout.addWidget(&verse_label);
    layout.addWidget(&text_browser);
    layout.addLayout(&hbox_layout);
    setLayout(&layout);
}

void ChapterWidget::load(const QString &book, int chapter,
                         const QString &content, int scroll_to_verse,
                         int max_verse)
{
    book_and_chapter_label.setText(
        QString("<h1 align=\"center\">%1 %2</h1>").arg(book).arg(chapter));

    text_browser.setHtml(content);
    // contents.emplace_back(content);
    // books.emplace_back(book);
    // chapters.push_back(chapter);
    // trigger_vscrollbar_value.clear();
    // trigger_vscrollbar_value.reserve(max_verse);
    if (scroll_to_verse != 1)
    {
        auto scroll_to_verse_str{QString::number(scroll_to_verse)};
        text_browser.scrollToAnchor(scroll_to_verse_str);
    }
    verse_label.hide();
}

void ChapterWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        // contents.pop_back();
        // books.pop_back();
        // chapters.pop_back();
        // if (!vscrollbar_values.empty())
        // {
        //     text_browser.setHtml(contents.back());
        //     text_browser.verticalScrollBar()->setValue(
        //         vscrollbar_values.back());
        //     book_and_chapter_label.setText(
        //         QString("<h1 align=\"center\">%1 %2</h1>")
        //             .arg(books.back())
        //             .arg(chapters.back()));

        //     fill_trigger_vscrollbar_value();

        //     vscrollbar_values.pop_back();
        // }
        // else
        {
            emit go_back();
        }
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
//             assert(trigger_vscrollbar_value.size() !=
//                    format.anchorNames()[0].toInt() - 1);
//             auto emplaced{trigger_vscrollbar_value.emplace_back(
//                 rect_for_position(doc, block.position()).top())};
//             // qDebug() << QString("Verse %1 vscrollbar value: %2")
//             //                 .arg(trigger_vscrollbar_value.size())
//             //                 .arg(emplaced);
//             continue;
//         }
//         for (auto it{block.begin()}; !it.atEnd(); ++it)
//         {
//             auto fragment{it.fragment()};
//             format = fragment.charFormat();
//             if (format.isAnchor() && !format.anchorNames().isEmpty())
//             {
//                 auto emplaced{trigger_vscrollbar_value.emplace_back(
//                     rect_for_position(doc, fragment.position()).top())};
//                 // qDebug() << QString("Verse %1 vscrollbar value: %2")
//                 //                 .arg(trigger_vscrollbar_value.size())
//                 //                 .arg(emplaced);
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

// void ChapterWidget::stack()
// {
//     if (contents.size() == max_history_count)
//     {
//         // QMessageBox msg_box{this};
//         // msg_box.setText("Your history is full, back up!");
//         // msg_box.exec();
//         // return;
//         books.erase(books.begin());
//         chapters.erase(chapters.begin());
//         contents.erase(contents.begin());
//         vscrollbar_values.erase(vscrollbar_values.begin());
//         NumpadWidget::set_book(books.front());
//     }
//     vscrollbar_values.emplace_back(text_browser.verticalScrollBar()->value());
// }