#include "home_widget.h"

#include <QApplication>

HomeWidget::HomeWidget()
    : ot{"<h1 align=\"center\"><a href=\"ot\">Old Testament</a></h1>"},
      nt{"New Testament"}
{
    layout.addStretch(1);
    layout.addWidget(&ot);
    // layout.addSpacing(1);
    layout.addWidget(&nt);
    layout.addStretch(1);
    setLayout(&layout);

    connect(&ot, &QLabel::linkActivated, [this]() { emit goto_ot(); });
    connect(&nt, &QPushButton::clicked, [this]() { emit goto_nt(); });
}

void HomeWidget::showEvent(QShowEvent *event)
{
    emit button_height(ot.height());
}