#ifndef LOADER_H
#define LOADER_H

#include <QObject>
#include <QSqlQuery>

class Loader : public QObject
{
    Q_OBJECT
public:
    Loader();

    void load_books();
    void finding_max_verse(const QString &book, int chapter);
    void load_chapter(const QString &book, int chapter);
    void load_verse(const QString &book, int chapter, int verse);
    void load_word(const QString &language, int strong);
signals:
    void books_loaded(const QString &html, const std::vector<QString> &books,
                      const std::vector<int> &chapters);
    void max_verse_found(int max_verse);
    void chapter_loaded(const QString &html);
    void verse_loaded(const QString &html);
    void word_loaded(const QString &title, const QString &html);

private:
    void init();
    QString to_footnote(const QString &raw_footnote) const;

    bool ever_init;
    bool ever_emit_books_loaded;
};

#endif