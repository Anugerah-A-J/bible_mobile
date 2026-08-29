#include "bible.h"

#include <QKeyEvent>
#include <QMessageBox>

Bible::Bible() : loading_label{"<h1 align=\"center\">Loading...<h1>"}
{
    addWidget(&home_widget);
    addWidget(&book_widget);
    addWidget(&numpad_widget);
    addWidget(&verse_widget);
    addWidget(&loading_label);

    loader.moveToThread(&loader_thread);

    connect(&home_widget, &HomeWidget::goto_ot,
            [this]() { setCurrentWidget(&loading_label); });
    connect(&home_widget, &HomeWidget::goto_ot, &loader,
            &Loader::load_ot_books);

    connect(&loader, &Loader::ot_books_loaded, this,
            &Bible::ot_books_loaded); // use lambda as slot doesnt work here

    connect(&home_widget, &HomeWidget::goto_nt,
            [this]() { setCurrentWidget(&loading_label); });
    connect(&home_widget, &HomeWidget::goto_nt, &loader,
            &Loader::load_nt_books);

    connect(&loader, &Loader::nt_books_loaded, this,
            &Bible::nt_books_loaded); // use lambda as slot doesnt work here

    connect(&book_widget, &BookWidget::go_back,
            [this]() { setCurrentWidget(&home_widget); });
    //     connect(&book_widget, &QTextBrowser::anchorClicked,
    //             [this](const QUrl &book)
    //             {
    //                 numpad_widget.set_book(book.toString());
    //                 setCurrentWidget(&numpad_widget);
    //             });

    connect(&numpad_widget, &NumpadWidget::go_back,
            [this]() { setCurrentWidget(&book_widget); });
    connect(&numpad_widget, &NumpadWidget::go_next,
            [this](const QString &book, int chapter, int verse, int max_verse)
            {
                verse_widget.load(book, chapter, verse, max_verse);
                setCurrentWidget(&verse_widget);
            });
    connect(&numpad_widget, &NumpadWidget::loading,
            [this]() { setCurrentWidget(&loading_label); });
    connect(&numpad_widget, &NumpadWidget::loaded,
            [this]() { setCurrentWidget(&numpad_widget); });

    connect(&verse_widget, &VerseWidget::go_back,
            [this]() { setCurrentWidget(&numpad_widget); });

    loader_thread.start();
}

Bible::~Bible()
{
    loader_thread.quit();
    loader_thread.wait();
}

void Bible::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        QMessageBox msg_box{this};
        msg_box.setText("Exit?");
        msg_box.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        msg_box.setDefaultButton(QMessageBox::Yes);
        switch (msg_box.exec())
        {
        case QMessageBox::Yes:
            QCoreApplication::quit();
            break;
        }
        break;
    }
}

void Bible::ot_books_loaded(const QString &html,
                            const std::vector<QString> &books)
{
    book_widget.load_ot(html, books);
    setCurrentWidget(&book_widget);
}

void Bible::nt_books_loaded(const QString &html,
                            const std::vector<QString> &books)
{
    book_widget.load_nt(html, books);
    setCurrentWidget(&book_widget);
}