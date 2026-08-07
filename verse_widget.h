#ifndef VERSE_WIDGET_H
#define VERSE_WIDGET_H

#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>

class VerseWidget : public QTextBrowser
{
    Q_OBJECT
public:
    VerseWidget();

    void load(const QString &book, int chapter, int scroll_to_verse);

signals:
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;
};

#endif