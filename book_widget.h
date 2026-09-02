#ifndef BOOK_WIDGET_H
#define BOOK_WIDGET_H

#include <QTextBrowser>

class BookWidget : public QTextBrowser
{
    Q_OBJECT
public:
    BookWidget();

    void load_ot(const QString &ot_content, const QString &nt_content,
                 const std::vector<QString> &books);
    void load_nt(const QString &ot_content, const QString &nt_content,
                 const std::vector<QString> &books);

    static const std::vector<QString> &get_books();
    static void prev(QString &book, int &chapter);
    static void next(QString &book, int &chapter);

signals:
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;
    void load(const QString &ot_content, const QString &nt_content,
              const std::vector<QString> &books);

    inline static std::vector<QString> books{};
    inline static std::vector<int> max_chapters{};
    inline static QString ot_books_content{};
    inline static QString nt_books_content{};
};

#endif