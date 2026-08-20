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

    static const std::vector<QString> &get_books();

signals:
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;

    inline static std::vector<QString> books{};
    inline static QString ot_books_html{};
    inline static QString nt_books_html{};
};

#endif