#ifndef VERSE_WIDGET_H
#define VERSE_WIDGET_H

#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>

class VerseWidget : public QWidget
{
    Q_OBJECT
public:
    VerseWidget();

    void load(const QString &title, const QString &content);

signals:
    void go_back();
    void go_to(const QString &book, int chapter, int verse);

private:
    void keyPressEvent(QKeyEvent *event) override;

    QVBoxLayout layout;
    QLabel title_bar;
    QTextBrowser text_browser;
};

#endif