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

    void prepare_for_loading(int strong);
    void load(const QString &content);

    void reload(const QStringList &titles, const QString &content,
                int vscrollbar_value) override;
    QStringList titles() const override;
    QString content() const override;
    int vscrollbar_value() const override;

signals:
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;

    QVBoxLayout layout;
    QLabel title_bar;
    QTextBrowser text_browser;
};

#endif