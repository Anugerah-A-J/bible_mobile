#ifndef NUMPAD_WIDGET_H
#define NUMPAD_WIDGET_H

#include <QGridLayout>
#include <QLabel>
#include <QWidget>

class NumpadWidget : public QWidget
{
    Q_OBJECT
public:
    NumpadWidget();

    void set_book(const QString &book);

    static auto constexpr backspace_symbol{"&#x232B;"};
    static auto constexpr enter_symbol{"&#x21B5;"};

signals:
    void go_back();
    void go_next(const QString &book, int chapter, int verse);

private:
    void keyPressEvent(QKeyEvent *event) override;

    QGridLayout layout;

    QLabel prompt;
    QLabel input;
    QString input_text;
    std::array<QLabel, 10> num_key;
    QLabel enter_key;
    QLabel backspace_key;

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