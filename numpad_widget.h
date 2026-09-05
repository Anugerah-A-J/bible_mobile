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

    static void set_max_chapter(int);
    void set_max_verse(int);

signals:
    void go_back();
    void goto_verse_mode(const QString &book, int chapter);
    void go_next(const QString &book, int chapter, int verse, int max_verse);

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

public:
    inline static QString book{};

private:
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
};

#endif