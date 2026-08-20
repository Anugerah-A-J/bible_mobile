#ifndef VERSE_WIDGET_H
#define VERSE_WIDGET_H

#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>

class VerseWidget : public QWidget
{
    Q_OBJECT
public:
    VerseWidget();

    void load(const QString &book, int chapter, int scroll_to_verse,
              int max_verse);

signals:
    void go_back();

private:
    void keyPressEvent(QKeyEvent *event) override;
    void fill_trigger_vscrollbar_value();
    QRectF rect_for_position(QTextDocument *doc, int position) const;
    void showEvent(QShowEvent *event) override;
    QString to_footnote(const QString &raw_footnote) const;

    QVBoxLayout layout;
    QLabel book_and_chapter_label;
    QLabel verse_label;
    QTextBrowser text_browser;
    std::vector<int> trigger_vscrollbar_value;
    static constexpr auto max_history_count{3};
    std::vector<QString> book_and_chapter_label_texts;
    std::vector<QString> htmls;
    std::vector<int> vscrollbar_values;
};

#endif