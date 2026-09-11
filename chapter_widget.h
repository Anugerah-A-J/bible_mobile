#ifndef VERSE_WIDGET_H
#define VERSE_WIDGET_H

#include "rich_text_button.h"

#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>

class ChapterWidget : public QWidget
{
    Q_OBJECT
public:
    ChapterWidget();

    void load(const QString &book, int chapter, const QString &content,
              int scroll_to_verse, int max_verse);

signals:
    void go_back();
    void go_to(const QString &book, int chapter, int verse);

private:
    void keyPressEvent(QKeyEvent *event) override;
    // void fill_trigger_vscrollbar_value();
    // QRectF rect_for_position(QTextDocument *doc, int position) const;
    // void showEvent(QShowEvent *event) override;
    // void stack();

    QVBoxLayout layout;
    QLabel book_and_chapter_label;
    QLabel verse_label;
    QTextBrowser text_browser;

    QHBoxLayout hbox_layout;
    QPixmap prev_pixmap;
    QPixmap next_pixmap;
    RichTextButton prev_button;
    QLabel dummy;
    RichTextButton next_button;

    // std::vector<int> trigger_vscrollbar_value;
    // static constexpr auto max_history_count{9};
    // std::vector<QString> books;
    // std::vector<int> chapters;
    // std::vector<QString> contents;
    // std::vector<int> vscrollbar_values;
};

#endif