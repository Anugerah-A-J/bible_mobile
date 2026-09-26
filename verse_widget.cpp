#include "verse_widget.h"
// #include "book_widget.h"
// #include "numpad_widget.h"

#include <QAbstractTextDocumentLayout>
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
    connect(&text_browser, &QTextBrowser::anchorClicked,
            [this](const QUrl &href)
            {
                auto href_str{href.toString()};
                auto href_str_lst{href_str.split("/")};

                auto language{href_str_lst[0]};
                auto strong{href_str_lst[1]};

                emit go_to(language, strong.toInt());
                qDebug() << QString("VerseWidget::go_to(%1, %2)")
                                .arg(language)
                                .arg(strong);
            });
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
    current_content = content;
    text_browser.setHtml(content);
}

void VerseWidget::reload(const QStringList &titles, const QString &content,
                         int vscrollbar_value)
{
    title_bar.setText(titles.front());
    current_content = content;
    text_browser.setHtml(content);
    text_browser.verticalScrollBar()->setValue(vscrollbar_value);
}

QStringList VerseWidget::titles() const { return {title_bar.text()}; }

QString VerseWidget::content() const { return current_content; }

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