#ifndef BOOK_WIDGET_H
#define BOOK_WIDGET_H

#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>

class BookWidget : public QWidget
{
    Q_OBJECT
public:
    BookWidget();

    void load(const QString &html, const std::vector<QString> &books,
              const std::vector<int> &chapters);

    static const std::vector<QString> &get_books();

    // transform book and chapter to its previous neighbor
    // return true when changed, false when not changed
    static bool prev(QString &book, int &chapter);

    // transform book and chapter to its next neighbor
    // return true when changed, false when not changed
    static bool next(QString &book, int &chapter);
    static int chapter(const QString &book);

    void scroll_to_book(const QString &book);

signals:
    void go_back();
    void book_chosen(const QString &book);

private:
    void keyPressEvent(QKeyEvent *event) override;

    QVBoxLayout layout;
    QLabel title_bar;

    QTextBrowser text_browser;

    inline static std::vector<QString> books{};
    inline static std::vector<int> chapters{};
    inline static QString html{};
};

#endif