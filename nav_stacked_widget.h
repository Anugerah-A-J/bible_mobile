#ifndef NAV_STACKED_WIDGET_H
#define NAV_STACKED_WIDGET_H

#include <QStringList>
#include <QWidget>

class NavStackedWidget : public QWidget
{
public:
    virtual void reload(const QStringList &titles, const QString &content,
                        int vscrollbar_value) = 0;
    virtual QStringList titles() const        = 0;
    virtual QString content() const           = 0;
    virtual int vscrollbar_value() const      = 0;
};

#endif