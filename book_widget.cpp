#include "book_widget.h"

#include <QKeyEvent>
#include <QPushButton>
#include <QScroller>
#include <QSqlQuery>

BookWidget::BookWidget() : button_height{0}, shown_button_count{0}
{
    widget.setLayout(&widget_layout);
    setWidget(&widget);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // setStyleSheet("border: 1px solid red;");
    QScroller::grabGesture(viewport(), QScroller::LeftMouseButtonGesture);
}

void BookWidget::show_ot()
{
    load(R"sql(
        SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Hebrew';
    )sql");
}

void BookWidget::show_nt()
{
    load(R"sql(
        SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Greek';
    )sql");
}

void BookWidget::set_button_height(int height) { button_height = height; }

void BookWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key())
    {
    case Qt::Key_Back:
        qDebug() << "Back: Book to Home";
        emit go_back();
        break;
    }
}

void BookWidget::showEvent(QShowEvent *event)
{
    widget.setFixedWidth(viewport()->width());
    widget.setFixedHeight(widget_layout.contentsMargins().top() +
                          widget_layout.contentsMargins().bottom() +
                          widget_layout.spacing() * (shown_button_count - 1) +
                          button_height * shown_button_count);
    // qDebug() << "button text: "
    //          << static_cast<QPushButton *>(widget_layout.itemAt(0)->widget())
    //                 ->text();
    // qDebug() << "button min height: "
    //          << widget_layout.itemAt(0)->widget()->minimumHeight();
    // qDebug() << "button height: "
    //          << widget_layout.itemAt(0)->widget()->height();
    // qDebug() << "button max height: "
    //          << widget_layout.itemAt(0)->widget()->maximumHeight();
    // qDebug() << "width: " << width();
    // qDebug() << "height: " << height();
    // qDebug() << "viewport width: " << viewport()->width();
    // qDebug() << "viewport height: " << viewport()->height();
    // qDebug() << "widget width: " << widget.width();
    // qDebug() << "widget height: " << widget.height();
}

void BookWidget::load(const QString &sql)
{
    QSqlQuery query{sql};

    int i{0};
    while (query.next())
    {
        QString book = query.value(0).toString();

        if (i < widget_layout.count())
        {
            auto button{
                static_cast<QPushButton *>(widget_layout.itemAt(i)->widget())};
            button->setText(book);
            button->show();
            // qDebug() << "Set existing button for: " << book;
        }
        else
        {
            auto button{new QPushButton(book)};
            button->setFixedHeight(button_height);
            connect(button, &QPushButton::clicked,
                    [this, button]() { emit chosen(button->text()); });
            widget_layout.addWidget(button);
            // qDebug() << "Add new button for: " << book;
        }

        i++;
    }
    shown_button_count = i;
    for (; i < widget_layout.count(); i++)
    {
        widget_layout.itemAt(i)->widget()->hide();
    }
}