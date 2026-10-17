#ifndef CHAPTER_WIDGET_H
#define CHAPTER_WIDGET_H

#include "nav_stacked_widget.h"
#include "rich_text_button.h"

#include <QLabel>
#include <QTextBrowser>
#include <QVBoxLayout>

class ChapterWidget : public NavStackedWidget
{
    Q_OBJECT
public:
    ChapterWidget();

    void prepare_for_loading(const QString &book, int chapter,
                             int scroll_to_verse);
    void load(const QString &html, int max_verse);

    void reload(const QStringList &titles, const QString &html,
                int vscrollbar_value) override;
    QStringList titles() const override;
    QString html() const override;
    int vscrollbar_value() const override;

    QString get_book() const;
    QString get_chapter() const;

    void scroll_to(int verse);

signals:
    void go_back();
    void go_to(const QString &book, int chapter, int scroll_to_verse);
    void load_verse(const QString &book, int chapter, int verse);
    void change_book(const QString &current_book);
    void change_chapter(const QString &current_book);
    void change_verse(const QString &current_book, int current_chapter,
                      int max_verse);

private:
    void keyPressEvent(QKeyEvent *event) override;
    void fill_trigger_vscrollbar_value();
    QRectF rect_for_position(QTextDocument *doc, int position) const;
    void showEvent(QShowEvent *event) override;
    // void stack();

    QVBoxLayout layout;

    QHBoxLayout top_hbox_layout;
    RichTextButton book_button;
    RichTextButton chapter_button;

    QLabel hdg_label;
    std::vector<QString> hdg;
    std::vector<int> hdg_vscrollbar_value;

    QTextBrowser text_browser;

    QHBoxLayout bottom_hbox_layout;
    QPixmap prev_pixmap;
    QPixmap next_pixmap;
    QPixmap scroll_to_pixmap;
    RichTextButton prev_button;
    RichTextButton scroll_to_button;
    RichTextButton next_button;
    std::array<QLabel, 2> dummies; // to enlarge the height of the three buttons

    int scroll_to_verse;
    QString book;
    QString chapter;
    int max_verse;
    QString
        current_html; // mandatory because text_browser.toHtml != the real html
};

#endif