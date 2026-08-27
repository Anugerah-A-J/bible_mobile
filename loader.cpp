#include "loader.h"

#include <QSqlDatabase>

void Loader::load_ot_books()
{
    init();
    QSqlQuery query{R"sql(
        SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Hebrew';
    )sql"};
    emit ot_books_loaded(query);
}

void Loader::load_nt_books()
{
    init();
    QSqlQuery query{R"sql(
        SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Greek';
    )sql"};
    emit nt_books_loaded(query);
}

void Loader::init()
{
    if (QSqlDatabase().isValid())
    {
        return;
    }
    auto bsb{QSqlDatabase::addDatabase("QSQLITE")};
    bsb.setDatabaseName(":/db/bsb.db");
    bsb.setConnectOptions("QSQLITE_OPEN_READONLY;QSQLITE_USE_QT_VFS");
    bsb.open();
}