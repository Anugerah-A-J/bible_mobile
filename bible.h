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

    static constexpr auto max_nav_stack_count{9};
    std::vector<QStringList> titles;
    std::vector<QString> contents;
    std::vector<int> vscrollbar_values;
    void push_nav_stack_1(const QStringList &title, const QString &content);
    void pop_nav_stack(const NavStackElement &nav_stack_element);
    void push_nav_stack_2(int vscrollbar_value);
};

#endif