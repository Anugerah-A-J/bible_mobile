#ifndef BIBLE_H
#define BIBLE_H

// #include <QTextBrowser>

#include <QStackedLayout>
#include <QWidget>

#include "book_widget.h"
#include "home_widget.h"
#include "numpad_widget.h"
#include "verse_widget.h"

class Bible : public QWidget
{
public:
    Bible();

private:
    void keyPressEvent(QKeyEvent *event) override;

    QStackedLayout layout;

    HomeWidget home_widget;
    BookWidget book_widget;
    NumpadWidget numpad_widget;
    VerseWidget verse_widget;
};

#endif