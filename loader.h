#ifndef LOADER_H
#define LOADER_H

#include <QObject>
#include <QSqlQuery>

class Loader : public QObject
{
    Q_OBJECT
public:
    Loader();

    void load_ot_books();
    void load_nt_books();
    void finding_max_chapter(const QUrl &book);
    void finding_max_verse(const QString &book, int chapter);
    void load_verses_1(const QString &book, int chapter, int scroll_to_verse,
                       int max_verse);
    void load_verses_2(const QString &book, int chapter, int scroll_to_verse);
signals:
    void ot_books_loaded(const QString &content,
                         const std::vector<QString> &books);
    void nt_books_loaded(const QString &content,
                         const std::vector<QString> &books);
    void max_chapter_found(int max_chapter);
    void max_verse_found(int max_verse);
    void verses_loaded(const QString &book_and_chapter_text,
                       const QString &content, int scroll_to_verse,
                       int max_verse);

private:
    void init();
    QString to_footnote(const QString &raw_footnote) const;

    bool ever_init;
    bool ever_emit_ot_books_loaded;
    bool ever_emit_nt_books_loaded;
};

#endif