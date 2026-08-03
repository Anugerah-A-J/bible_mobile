#ifndef NUMPAD_WIDGET_H
#define NUMPAD_WIDGET_H

#include <QGridLayout>
#include <QLabel>
#include <QToolButton>
#include <QWidget>

class NumpadWidget : public QWidget
{
    Q_OBJECT
public:
    NumpadWidget();

    void set_book(const QString &book);

signals:
    void go_back();
    void go_next(const QString &book, int chapter, int verse);

private:
    void keyPressEvent(QKeyEvent *event) override;

    QGridLayout layout;

    QLabel prompt;
    QLabel input;
    std::array<QToolButton, 10> num_key;
    QToolButton enter_key;
    QToolButton backspace_key;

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