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

    void load(const QString &book, int chapter, int scroll_to_verse,
              int max_verse);

signals:
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;

    QVBoxLayout layout;
    QLabel book_and_chapter_label;
    QLabel verse_label;
    QTextBrowser text_browser;
// #define USE_VECTOR
#ifndef USE_VECTOR
    int current_verse;
    int trigger_vscrollbar_value;
    bool verse_lag; // current verse lag behind verse label
#endif
#ifdef USE_VECTOR
    std::vector<int> trigger_vscrollbar_value;
#endif
};

#endif