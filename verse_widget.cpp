#include "verse_widget.h"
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

VerseWidget::VerseWidget()
{
    text_browser.verticalScrollBar()->setDisabled(true);
    text_browser.horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(text_browser.viewport(),
                           QScroller::LeftMouseButtonGesture);
    text_browser.setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    text_browser.setOpenLinks(false);
    // connect(&text_browser, &QTextBrowser::anchorClicked,
    //         [this](const QUrl &href)
    //         {
    //             auto href_str{href.toString()};
    //             qDebug() << QString("link clicked: %1").arg(href_str);
    //             if (href_str.contains("google"))
    //             {
    //                 QDesktopServices::openUrl(href);
    //             }
    //             else
    //             {
    //                 auto href_str_lst{href_str.split("/")};

    //                 auto book{href_str_lst[0]};
    //                 auto chapter{href_str_lst[1]};
    //                 chapter.remove(QRegularExpression("–.*"));

    //                 if (href_str_lst.size() == 3)
    //                 {
    //                     auto verse{href_str_lst[2]};
    //                     verse.remove(QRegularExpression("–.*"));
    //                     emit go_to(book, chapter.toInt(), verse.toInt());
    //                     qDebug() << QString("go_to(%1, %2, %3)")
    //                                     .arg(book)
    //                                     .arg(chapter)
    //                                     .arg(verse);
    //                 }
    //                 else
    //                 {
    //                     emit go_to(book, chapter.toInt(), 1);
    //                     qDebug() << QString("go_to(%1, %2, %3)")
    //                                     .arg(book)
    //                                     .arg(chapter)
    //                                     .arg(1);
    //                 }
    //             }
    //         });
    layout.addWidget(&title_bar);
    layout.addWidget(&text_browser);
    setLayout(&layout);
}

void VerseWidget::prepare_for_loading(const QString &book, int chapter,
                                      int verse)
{
    title_bar.setText(QString("<h1 align=\"center\">%1 %2:%3</h1>")
                          .arg(book)
                          .arg(chapter)
                          .arg(verse));
}

void VerseWidget::load(const QString &content)
{
    text_browser.setHtml(content);
}

void VerseWidget::reload(const QStringList &titles, const QString &content,
                         int vscrollbar_value)
{
    title_bar.setText(titles.front());
    text_browser.setHtml(content);
    text_browser.verticalScrollBar()->setValue(vscrollbar_value);
}

QStringList VerseWidget::titles() const { return {title_bar.text()}; }

QString VerseWidget::content() const { return text_browser.toHtml(); }

int VerseWidget::vscrollbar_value() const
{
    return text_browser.verticalScrollBar()->value();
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