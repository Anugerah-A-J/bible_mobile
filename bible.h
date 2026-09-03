#ifndef BIBLE_H
#define BIBLE_H

// #include <QTextBrowser>

#include <QStackedWidget>
#include <QThread>

#include "book_widget.h"
#include "home_widget.h"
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
    void show_loading_label();

    void ot_loaded(const QString &ot_content, const QString &nt_content,
                   const std::vector<QString> &books,
                   const std::vector<int> &chapters);
    void nt_loaded(const QString &ot_content, const QString &nt_content,
                   const std::vector<QString> &books,
                   const std::vector<int> &chapters);
    // void max_chapter_found(int max_chapter);
    void max_verse_found(int max_verse);
    void verses_loaded(const QString &book, int chapter, const QString &content,
                       int scroll_to_verse, int max_verse);

    HomeWidget home_widget;
    BookWidget book_widget;
    NumpadWidget numpad_widget;
    VerseWidget verse_widget;
    QLabel loading_label;

    QThread loader_thread;
    Loader loader;
};

#endif