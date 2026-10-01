#ifndef VERSE_WIDGET_H
#define VERSE_WIDGET_H

#include "nav_stacked_widget.h"

#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>

class VerseWidget : public NavStackedWidget
{
    Q_OBJECT
public:
    VerseWidget();

    void prepare_for_loading(const QString &book, int chapter, int verse);
    void load(const QString &html);

    void reload(const QStringList &titles, const QString &html,
                int vscrollbar_value) override;
    QStringList titles() const override;
    QString html() const override;
    int vscrollbar_value() const override;

signals:
    void go_back();
    void go_to(const QString &language, int strong);

private:
    void keyPressEvent(QKeyEvent *event) override;

    QVBoxLayout layout;
    QLabel title_bar;
    QTextBrowser text_browser;
    QString
        current_html; // mandatory because text_browser.toHtml != the real html
};

#endif