#ifndef BOOK_WIDGET_H
#define BOOK_WIDGET_H

#include <QScrollArea>
#include <QVBoxLayout>

class BookWidget : public QScrollArea
{
    Q_OBJECT
public:
    BookWidget();

    void show_ot();
    void show_nt();

    void set_button_height(int height);

signals:
    void chosen(const QString &book);
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;
    void showEvent(QShowEvent *event) override;

    void load(const QString &sql);

    QWidget widget;
    QVBoxLayout widget_layout;
    int button_height;
    int shown_button_count;
};

#endif