#ifndef BIBLE_H
#define BIBLE_H

#include <QStackedWidget>
#include <QThread>

#include "book_widget.h"
#include "chapter_widget.h"
#include "loader.h"
#include "numpad_widget.h"
#include "verse_widget.h"
#include "word_widget.h"

class Bible : public QStackedWidget
{
public:
    Bible();
    ~Bible();

private:
    void keyPressEvent(QKeyEvent *event) override;
    void showEvent(QShowEvent *event) override;

    void set_contents_margin();

    void books_loaded(const QString &html, const std::vector<QString> &books,
                      const std::vector<int> &chapters);
    void max_verse_found(int max_verse);
    void chapter_loaded(const QString &html, int max_verse);
    void verse_loaded(const QString &html);
    void word_loaded(const QString &title, const QString &html);

    void exit();

    BookWidget book_widget;
    NumpadWidget numpad_widget;
    ChapterWidget chapter_widget;
    VerseWidget verse_widget;
    WordWidget word_widget;
    QLabel loading_label;

    QThread loader_thread;
    Loader loader;

    bool ever_set_contents_margin;
    bool ever_show_chapter_widget;

    static constexpr auto max_nav_stack_count{9};
    std::vector<QStringList> titles;
    std::vector<QString> htmls;
    std::vector<int> vscrollbar_values;
    std::vector<NavStackedWidget *> nav_stacked_widgets;
    void push_nav_stack(NavStackedWidget &nav_stacked_widget);
    void pop_nav_stack();
};

#endif