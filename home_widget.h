#ifndef HOME_WIDGET_H
#define HOME_WIDGET_H

#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

class HomeWidget : public QWidget
{
    Q_OBJECT
public:
    HomeWidget();

signals:
    void goto_ot();
    void goto_nt();

private:
    QVBoxLayout layout;
    QHBoxLayout ot_layout;
    QLabel ot;
    QHBoxLayout nt_layout;
    QLabel nt;
};

#endif