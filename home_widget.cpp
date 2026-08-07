#include "home_widget.h"

#include <QApplication>

HomeWidget::HomeWidget()
    : ot{R"(
        <h1 align="center">
            <a href="ot" style="text-decoration:none">
                Old Testament
            </a>
        </h1>
        )"},
      nt{R"(
        <h1 align="center">
            <a href="nt" style="text-decoration:none">
                New Testament
            </a>
        </h1>
        )"}
{
    ot.setStyleSheet("border:1px solid gray");
    nt.setStyleSheet("border:1px solid gray");

    ot_layout.addStretch(1);
    ot_layout.addWidget(&ot);
    ot_layout.addStretch(1);

    nt_layout.addStretch(1);
    nt_layout.addWidget(&nt);
    nt_layout.addStretch(1);

    layout.addStretch(1);
    layout.addLayout(&ot_layout);
    // layout.addSpacing(1);
    layout.addLayout(&nt_layout);
    layout.addStretch(1);
    setLayout(&layout);

    connect(&ot, &QLabel::linkActivated, [this]() { emit goto_ot(); });
    connect(&nt, &QLabel::linkActivated, [this]() { emit goto_nt(); });
}