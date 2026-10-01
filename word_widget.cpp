#include "word_widget.h"

#include <QKeyEvent>
#include <QScrollBar>
#include <QScroller>

WordWidget::WordWidget()
{
    text_browser.verticalScrollBar()->setDisabled(true);
    text_browser.horizontalScrollBar()->setDisabled(true);
    QScroller::grabGesture(text_browser.viewport(),
                           QScroller::LeftMouseButtonGesture);
    text_browser.setTextInteractionFlags(Qt::LinksAccessibleByMouse);
    text_browser.setOpenLinks(false);
    layout.addWidget(&title_bar);
    layout.addWidget(&text_browser);
    setLayout(&layout);
}

void WordWidget::load(const QString &title, const QString &html)
{
    title_bar.setText(QString("<h1 align=\"center\">%1</h1>").arg(title));
    text_browser.setHtml(html);
}

void WordWidget::reload(const QStringList &titles, const QString &html,
                        int vscrollbar_value)
{
    title_bar.setText(titles.front());
    text_browser.setHtml(html);
    text_browser.verticalScrollBar()->setValue(vscrollbar_value);
}

QStringList WordWidget::titles() const { return {title_bar.text()}; }

QString WordWidget::html() const { return text_browser.toHtml(); }

int WordWidget::vscrollbar_value() const
{
    return text_browser.verticalScrollBar()->value();
}

void WordWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        emit go_back();
        break;
    }
}