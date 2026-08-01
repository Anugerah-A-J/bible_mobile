#ifndef HOME_WIDGET_H
#define HOME_WIDGET_H

#include <QPushButton>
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
    void button_height(int);

private:
    void showEvent(QShowEvent *event) override;

    QVBoxLayout layout;
    QPushButton ot;
    QPushButton nt;
};

#endif