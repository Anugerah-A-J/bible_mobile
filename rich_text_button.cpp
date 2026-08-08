#include "rich_text_button.h"

RichTextButton::RichTextButton(const QString &text) : QLabel{text}
{
    setAlignment(Qt::AlignCenter);
    setStyleSheet("border:1px solid gray");
}

void RichTextButton::mousePressEvent(QMouseEvent *ev) { emit clicked(); }