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

    void load_ot(const QString &ot_content, const QString &nt_content,
                 const std::vector<QString> &books,
                 const std::vector<int> &chapters);
    void load_nt(const QString &ot_content, const QString &nt_content,
                 const std::vector<QString> &books,
                 const std::vector<int> &chapters);

    static const std::vector<QString> &get_books();

    // transform book and chapter to its previous neighbor
    // return true when changed, false when not changed
    static bool prev(QString &book, int &chapter);

    // transform book and chapter to its next neighbor
    // return true when changed, false when not changed
    static bool next(QString &book, int &chapter);
    static int chapter(const QString &book);

signals:
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;
    void load(const QString &ot_content, const QString &nt_content,
              const std::vector<QString> &books,
              const std::vector<int> &chapters);

    QVBoxLayout layout;
    QLabel title_bar;

public:
    QTextBrowser text_browser;

private:
    inline static std::vector<QString> books{};
    inline static std::vector<int> chapters{};
    inline static QString ot_content{};
    inline static QString nt_content{};
};

#endif