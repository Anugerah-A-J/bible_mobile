#include "bible.h"

#include <QKeyEvent>
#include <QMessageBox>

Bible::Bible()
{
    layout.addWidget(&home_widget);
    layout.addWidget(&book_widget);
    layout.addWidget(&numpad_widget);
    layout.addWidget(&verse_widget);
    setLayout(&layout);

    connect(&home_widget, &HomeWidget::goto_ot,
            [this]()
            {
                book_widget.load_ot();
                layout.setCurrentWidget(&book_widget);
            });
    connect(&home_widget, &HomeWidget::goto_nt,
            [this]()
            {
                book_widget.load_nt();
                layout.setCurrentWidget(&book_widget);
            });

    connect(&book_widget, &BookWidget::go_back,
            [this]() { layout.setCurrentWidget(&home_widget); });
    connect(&book_widget, &QTextBrowser::anchorClicked,
            [this](const QUrl &book)
            {
                numpad_widget.set_book(book.toString());
                layout.setCurrentWidget(&numpad_widget);
            });

    connect(&numpad_widget, &NumpadWidget::go_back,
            [this]() { layout.setCurrentWidget(&book_widget); });
    connect(&numpad_widget, &NumpadWidget::go_next,
            [this](const QString &book, int chapter, int verse, int max_verse)
            {
                verse_widget.load(book, chapter, verse, max_verse);
                layout.setCurrentWidget(&verse_widget);
            });

    connect(&verse_widget, &VerseWidget::go_back,
            [this]() { layout.setCurrentWidget(&numpad_widget); });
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