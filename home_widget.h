#ifndef HOME_WIDGET_H
#define HOME_WIDGET_H

#include <QGridLayout>
#include <QWidget>

#include "rich_text_button.h"

class HomeWidget : public QWidget
{
    Q_OBJECT
public:
    HomeWidget();

signals:
    void goto_ot();
    void goto_nt();

private:
    QGridLayout layout;
    RichTextButton ot;
    QLabel spacer;
    RichTextButton nt;
};

#endif