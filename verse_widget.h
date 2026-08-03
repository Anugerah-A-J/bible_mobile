#ifndef VERSE_WIDGET_H
#define VERSE_WIDGET_H

#include <QLabel>
#include <QScrollArea>
#include <QVBoxLayout>

class VerseWidget : public QScrollArea
{
    Q_OBJECT
public:
    VerseWidget();

    void show(const QString &book, int chapter, int verse);

signals:
private:
    void insert_or_override(int index, const QString &hdg_or_crossref_or_verse);
    void insert_or_override(int index, const QString &original,
                            const QString &translit, const QString &parsing,
                            const QString &bsb, const QString &footnotes);

    QWidget widget;
    QVBoxLayout widget_layout;
    class RowLabel : public QHBoxLayout
    {
    public:
        RowLabel(const QString &hdg_or_crossref_or_verse);
        RowLabel(const QString &original, const QString &translit,
                 const QString &parsing, const QString &bsb,
                 const QString &footnotes);

        void set_text(const QString &hdg_or_crossref_or_verse);
        void set_text(const QString &original, const QString &translit,
                      const QString &parsing, const QString &bsb,
                      const QString &footnotes);

    private:
        QLabel col_1;
        QLabel col_2;
    };
    // int button_height;
    int shown_word_count;
};

#endif