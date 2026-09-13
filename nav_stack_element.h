#ifndef NAV_STACK_ELEMENT_H
#define NAV_STACK_ELEMENT_H

#include <QStringList>

class NavStackElement
{
public:
    virtual void reload(const QStringList &titles, const QString &content,
                        int vscrollbar_value) const = 0;
};

#endif