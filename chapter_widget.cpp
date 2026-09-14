#include "chapter_widget.h"
// #include "book_widget.h"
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
      dummy{"<h1></h1>"}
{
    text_browser.verticalScrollBar()->setDisabled(true);
    text_browser.horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(text_browser.viewport(),
                           QScroller::LeftMouseButtonGesture);
    text_browser.setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    text_browser.setOpenLinks(false);
    connect(text_browser.verticalScrollBar(), &QAbstractSlider::valueChanged,
            [this](int value)
            {
                if (hdg_vscrollbar_value.empty())
                {
                    return;
                }
                auto upper{std::upper_bound(hdg_vscrollbar_value.begin(),
                                            hdg_vscrollbar_value.end(), value)};
                if (upper != hdg_vscrollbar_value.end())
                {
                    auto i{std::distance(hdg_vscrollbar_value.begin(), upper)};
                    if (i == 0)
                    {
                        hdg_label.hide();
                        return;
                    }
                    hdg_label.show();
                    hdg_label.setText(hdg.at(i - 1));
                }
                else
                {
                    hdg_label.show();
                    hdg_label.setText(hdg.back());
                }
            });
    connect(&text_browser, &QTextBrowser::anchorClicked,
            [this](const QUrl &href)
            {
                auto href_str{href.toString()};
                qDebug() << QString("link clicked: %1").arg(href_str);
                if (href_str.contains("translation"))
                {
                    // QDesktopServices::openUrl(href);
                    auto href_str_lst{href_str.split("/")};
                    auto book{href_str_lst[0]};
                    auto chapter{href_str_lst[1].toInt()};
                    auto verse{href_str_lst[2].toInt()};
                    emit goto_verse(book, chapter, verse);
                }
                else
                {
                    // stack();
                    auto href_str_lst{href_str.split("/")};

                    auto book{href_str_lst[0]};
                    auto chapter{href_str_lst[1]};
                    chapter.remove(QRegularExpression("–.*"));

                    if (href_str_lst.size() == 3)
                    {
                        auto verse{href_str_lst[2]};
                        verse.remove(QRegularExpression("–.*"));
                        emit goto_chapter(book, chapter.toInt(), verse.toInt());
                        qDebug() << QString("goto_chapter(%1, %2, %3)")
                                        .arg(book)
                                        .arg(chapter)
                                        .arg(verse);
                    }
                    else
                    {
                        emit goto_chapter(book, chapter.toInt(), 1);
                        qDebug() << QString("goto_chapter(%1, %2, %3)")
                                        .arg(book)
                                        .arg(chapter)
                                        .arg(1);
                    }
                }
            });

    connect(&book_button, &RichTextButton::clicked,
            [this]() { emit choose_book(); });

    connect(&chapter_button, &RichTextButton::clicked,
            [this]() { emit choose_chapter(); });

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

    top_hbox_layout.addWidget(&book_button);
    top_hbox_layout.addWidget(&chapter_button);

    bottom_hbox_layout.addWidget(&prev_button, 1);
    bottom_hbox_layout.addWidget(&dummy);
    bottom_hbox_layout.addWidget(&next_button, 1);

    layout.addLayout(&top_hbox_layout);
    layout.addWidget(&hdg_label);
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
}

void ChapterWidget::load(const QString &content)
{
    text_browser.setHtml(content);
    if (scroll_to_verse != 1)
    {
        auto scroll_to_verse_str{QString::number(scroll_to_verse)};
        text_browser.scrollToAnchor(scroll_to_verse_str);
    }
    hdg.clear();
    hdg_vscrollbar_value.clear();
    hdg_label.hide();
}

void ChapterWidget::reload(const QStringList &titles, const QString &content,
                           int vscrollbar_value)
{
    book_button.setText(titles.front());
    chapter_button.setText(titles.back());
    text_browser.setHtml(content);
    text_browser.verticalScrollBar()->setValue(vscrollbar_value);
    hdg.clear();
    hdg_vscrollbar_value.clear();
    hdg_label.hide();
}

QStringList ChapterWidget::titles() const
{
    return {book_button.text(), chapter_button.text()};
}

QString ChapterWidget::content() const { return text_browser.toHtml(); }

int ChapterWidget::vscrollbar_value() const
{
    return text_browser.verticalScrollBar()->value();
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

void ChapterWidget::fill_trigger_vscrollbar_value()
{
    auto doc{text_browser.document()};
    for (auto block{doc->begin()}; block.isValid(); block = block.next())
    {
        auto format{block.charFormat()};
        if (format.isAnchor() && !format.anchorNames().isEmpty())
        {
            auto anchor_name{format.anchorNames().front()};
            if (!anchor_name.front().isNumber())
            {
                anchor_name
                    .replace(QRegularExpression("subhdg(.*)"),
                             "<h2 align=\"center\">\\1</h2>")
                    .replace(QRegularExpression("hdg(.*)"),
                             "<h1 align=\"center\">\\1</h1>");
                hdg.emplace_back(anchor_name);
                auto emplaced{hdg_vscrollbar_value.emplace_back(
                    rect_for_position(doc, block.position()).top())};
                qDebug() << QString("%1 at %2").arg(anchor_name).arg(emplaced);
            }
            continue;
        }
        for (auto it{block.begin()}; !it.atEnd(); ++it)
        {
            auto fragment{it.fragment()};
            format = fragment.charFormat();
            if (format.isAnchor() && !format.anchorNames().isEmpty())
            {
                auto anchor_name{format.anchorNames().front()};
                if (!anchor_name.front().isNumber())
                {
                    anchor_name
                        .replace(QRegularExpression("subhdg(.*)"),
                                 "<h2 align=\"center\">\\1</h2>")
                        .replace(QRegularExpression("hdg(.*)"),
                                 "<h1 align=\"center\">\\1</h1>");
                    hdg.emplace_back(anchor_name);
                    auto emplaced{hdg_vscrollbar_value.emplace_back(
                        rect_for_position(doc, fragment.position()).top())};
                    qDebug()
                        << QString("%1 at %2").arg(anchor_name).arg(emplaced);
                }
            }
        }
    }
}

QRectF ChapterWidget::rect_for_position(QTextDocument *doc, int position) const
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

void ChapterWidget::showEvent(QShowEvent *event)
{
    fill_trigger_vscrollbar_value();
}