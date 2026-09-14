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
    void load(const QString &content);

    void reload(const QStringList &titles, const QString &content,
                int vscrollbar_value) override;
    QStringList titles() const override;
    QString content() const override;
    int vscrollbar_value() const override;

signals:
    void go_back();
    void goto_chapter(const QString &book, int chapter, int scroll_to_verse);
    void goto_verse(const QString &book, int chapter, int verse);
    void choose_book();
    void choose_chapter();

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
    RichTextButton prev_button;
    QLabel dummy;
    RichTextButton next_button;

    int scroll_to_verse;
};

#endif