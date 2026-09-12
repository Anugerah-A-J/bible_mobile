#ifndef BIBLE_H
#define BIBLE_H

#include <QStackedWidget>
#include <QThread>

#include "book_widget.h"
#include "chapter_widget.h"
#include "loader.h"
#include "numpad_widget.h"
#include "verse_widget.h"

class Bible : public QStackedWidget
{
public:
    Bible();
    ~Bible();

private:
    void keyPressEvent(QKeyEvent *event) override;
    void showEvent(QShowEvent *event) override;

    void set_contents_margin();

    void books_loaded(const QString &content, const std::vector<QString> &books,
                      const std::vector<int> &chapters);
    void max_verse_found(int max_verse);
    void chapter_loaded(const QString &content);

    void exit();

    BookWidget book_widget;
    NumpadWidget numpad_widget;
    ChapterWidget chapter_widget;
    // VerseWidget verse_widget;
    QLabel loading_label;

    QThread loader_thread;
    Loader loader;

    bool ever_set_contents_margin;
};

#endif