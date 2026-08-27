#include "bible.h"

#include <QApplication>
#include <QSqlDatabase>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Bible bible;
    bible.show();

    return QApplication::exec();
}
