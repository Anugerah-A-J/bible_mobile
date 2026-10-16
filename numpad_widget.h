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
    void set_chapter(int);

    void pick_chapter_and_verse_1();
    void pick_chapter();
    void pick_verse();

signals:
    void pick_chapter_and_verse_2(const QString &book, int chapter);
    void chapter_and_verse_picked(const QString &book, int chapter, int verse);
    void go_back_from_pick_chapter_and_verse();
    void go_back_from_pick_chapter();
    void go_back_from_pick_verse();
    void chapter_picked(int chapter);
    void verse_picked(int verse);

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
    inline static NumpadWidget *instance{};
    enum class Mode
    {
        pick_chapter_and_verse_1,
        pick_chapter_and_verse_2,
        pick_chapter,
        pick_verse
    } mode;
};

#endif