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

    void set_book(const QString &book);

signals:
    void go_back();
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

    QString book;
    int chapter;
    int max_chapter;
    int verse;
    int max_verse;
    enum class Mode
    {
        chapter,
        verse
    } mode;
};

#endif