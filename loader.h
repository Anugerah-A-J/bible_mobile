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
    void chapter_loaded(const QString &html, int max_verse);
    void verse_loaded(const QString &html);
    void word_loaded(const QString &title, const QString &html);

private:
    void init();
    QString to_footnote(const QString &raw_footnote) const;
    QString format_link(const QString &raw_meaning_line) const;
    QString format_link(const QString &href, const QString &content) const;

    bool ever_init;
    bool ever_emit_books_loaded;
    const std::map<QString, QString> books{
        { "Gen",         "Genesis"},
        { "Exo",          "Exodus"},
        { "Lev",       "Leviticus"},
        { "Num",         "Numbers"},
        { "Deu",     "Deuteronomy"},
        { "Jos",          "Joshua"},
        { "Jdg",          "Judges"},
        { "Rut",            "Ruth"},
        { "1Sa",        "1 Samuel"},
        { "2Sa",        "2 Samuel"},
        { "1Ki",         "1 Kings"},
        { "2Ki",         "2 Kings"},
        { "1Ch",    "1 Chronicles"},
        { "2Ch",    "2 Chronicles"},
        { "Ezr",            "Ezra"},
        { "Neh",        "Nehemiah"},
        { "Est",          "Esther"},
        { "Job",             "Job"},
        { "Psa",           "Psalm"},
        { "Pro",        "Proverbs"},
        { "Ecc",    "Ecclesiastes"},
        { "Sng", "Song of Solomon"},
        { "Isa",          "Isaiah"},
        { "Jer",        "Jeremiah"},
        { "Lam",    "Lamentations"},
        { "Ezk",         "Ezekiel"},
        { "Dan",          "Daniel"},
        { "Hos",           "Hosea"},
        { "Jol",            "Joel"},
        { "Amo",            "Amos"},
        { "Oba",         "Obadiah"},
        { "Jon",           "Jonah"},
        { "Mic",           "Micah"},
        { "Nam",           "Nahum"},
        { "Hab",        "Habakkuk"},
        { "Zep",       "Zephaniah"},
        { "Hag",          "Haggai"},
        { "Zec",       "Zechariah"},
        { "Mal",         "Malachi"},
        { "Mat",         "Matthew"},
        { "Mrk",            "Mark"},
        { "Luk",            "Luke"},
        { "Jhn",            "John"},
        { "Act",            "Acts"},
        { "Rom",          "Romans"},
        { "1Co",   "1 Corinthians"},
        { "2Co",   "2 Corinthians"},
        { "Gal",       "Galatians"},
        { "Eph",       "Ephesians"},
        { "Php",     "Philippians"},
        { "Col",      "Colossians"},
        { "1Th", "1 Thessalonians"},
        { "2Th", "2 Thessalonians"},
        { "1Ti",       "1 Timothy"},
        { "2Ti",       "2 Timothy"},
        { "Tit",           "Titus"},
        { "Phm",        "Philemon"},
        { "Heb",         "Hebrews"},
        { "Jas",           "James"},
        { "1Pe",         "1 Peter"},
        { "2Pe",         "2 Peter"},
        { "1Jn",          "1 John"},
        { "2Jn",          "2 John"},
        { "3Jn",          "3 John"},
        { "Jud",            "Jude"},
        { "Rev",      "Revelation"},

        {"Jude",            "Jude"},
        {"1Pet",         "1 Peter"},
        {"Matt",         "Matthew"},
        {"1Cor",   "1 Corinthians"},
        {"Luke",            "Luke"},
        {"1Tim",       "1 Timothy"},
        {"Acts",            "Acts"}
    };
    QString books_pattern;
};

#endif