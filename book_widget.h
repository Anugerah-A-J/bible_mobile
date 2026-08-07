#ifndef BOOK_WIDGET_H
#define BOOK_WIDGET_H

#include <QTextBrowser>

class BookWidget : public QTextBrowser
{
    Q_OBJECT
public:
    BookWidget();

    void load_ot();
    void load_nt();

signals:
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;

    void load(const QString &sql);
};

#endif