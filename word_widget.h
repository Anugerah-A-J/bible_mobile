#ifndef WORD_WIDGET_H
#define WORD_WIDGET_H

#include "nav_stacked_widget.h"

#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>

class WordWidget : public NavStackedWidget
{
    Q_OBJECT
public:
    WordWidget();

    void load(const QString &title, const QString &html);

    void reload(const QStringList &titles, const QString &html,
                int vscrollbar_value) override;
    QStringList titles() const override;
    QString html() const override;
    int vscrollbar_value() const override;

signals:
    void go_back();
    void goto_chapter(const QString &book, int chapter, int scroll_to_verse);

private:
    void keyPressEvent(QKeyEvent *event) override;

    QVBoxLayout layout;
    QLabel title_bar;
    QTextBrowser text_browser;
};

#endif