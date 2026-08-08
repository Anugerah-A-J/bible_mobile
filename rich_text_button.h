#ifndef RICH_TEXT_BUTTON_H
#define RICH_TEXT_BUTTON_H

#include <QLabel>

class RichTextButton : public QLabel
{
    Q_OBJECT
public:
    explicit RichTextButton(const QString &text = "");

signals:
    void clicked();

private:
    void mousePressEvent(QMouseEvent *ev) override;
};

#endif