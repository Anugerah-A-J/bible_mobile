#ifndef NUMPAD_WIDGET_H
#define NUMPAD_WIDGET_H

#include <QGridLayout>
#include <QWidget>

#include "rich_text_button.h"

class NumpadWidget : public QWidget
{
    Q_OBJECT
public:
    NumpadWidget();

    static void set_book(const QString &book);
    void set_max_verse(int);

    void choose_chapter_and_verse();
    void change_chapter();
    void scroll_to();

signals:
    void go_to_verse_mode(const QString &book, int chapter);
    void go_to(const QString &book, int chapter, int verse);
    void go_back_from_choose_chapter_and_verse();
    void go_back_from_change_chapter();
    void go_back_from_scroll_to();
    void go_to_chapter(int chapter);
    void scroll_to_verse(int verse);

private:
    void keyPressEvent(QKeyEvent *event) override;

    QVBoxLayout layout;
    QGridLayout grid_layout;

    QLabel prompt;
    QLabel input;
    QString input_text;
    std::array<RichTextButton, 10> num_key;
    QLabel spacer_1;
    QLabel spacer_2;
    RichTextButton done_key;
    QPixmap done_pixmap;
    RichTextButton backspace_key;
    QPixmap backspace_pixmap;

private:
    inline static QString book{};
    inline static int max_chapter{};
    int chapter;
    int verse;
    int max_verse;
    enum class Mode
    {
        chapter,
        verse
    } mode;
    inline static NumpadWidget *instance{};
    enum class Purpose
    {
        choose_chapter_and_verse,
        change_chapter,
        scroll_to
    } purpose;
};

#endif