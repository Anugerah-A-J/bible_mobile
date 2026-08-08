#include "home_widget.h"

#include <QApplication>

HomeWidget::HomeWidget()
    : ot{"<h1>&nbsp;Old Testament&nbsp;</h1>"},
      nt{"<h1>&nbsp;New Testament&nbsp;</h1>"}
{
    layout.addWidget(&ot, 1, 1);
    layout.addWidget(&spacer, 2, 1);
    layout.addWidget(&nt, 3, 1);
    layout.setRowStretch(0, 1);
    layout.setRowStretch(4, 1);
    layout.setColumnStretch(0, 1);
    layout.setColumnStretch(2, 1);
    setLayout(&layout);

    connect(&ot, &RichTextButton::clicked, [this]() { emit goto_ot(); });
    connect(&nt, &RichTextButton::clicked, [this]() { emit goto_nt(); });
}