#include "loader.h"

#include <QSqlDatabase>
#include <QThread>

Loader::Loader()
    : ever_init{false}, ever_emit_ot_books_loaded{false},
      ever_emit_nt_books_loaded{false}
{
}

void Loader::load_ot_books()
{
    init();
    if (ever_emit_ot_books_loaded)
    {
        emit ot_books_loaded("", {});
        return;
    }
    QSqlQuery query{R"sql(
        SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Hebrew';
    )sql"};
    qDebug() << query.executedQuery();
    QString html, ot_book;
    std::vector<QString> ot_books;
    while (query.next())
    {
        ot_book = query.value(0).toString();
        ot_books.emplace_back(ot_book);
        html.append(QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                        .arg(ot_book));
    }
    ever_emit_ot_books_loaded = true;
    // QThread::sleep(1);
    emit ot_books_loaded(html, ot_books);
}

void Loader::load_nt_books()
{
    init();
    if (ever_emit_nt_books_loaded)
    {
        emit nt_books_loaded("", {});
        return;
    }
    QSqlQuery query{R"sql(
        SELECT DISTINCT "Book" FROM "bsb" WHERE "Language" = 'Greek';
    )sql"};
    qDebug() << query.executedQuery();
    QString html, nt_book;
    std::vector<QString> nt_books;
    while (query.next())
    {
        nt_book = query.value(0).toString();
        nt_books.emplace_back(nt_book);
        html.append(QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                        .arg(nt_book));
    }
    ever_emit_nt_books_loaded = true;
    // QThread::sleep(1);
    emit nt_books_loaded(html, nt_books);
}

void Loader::init()
{
    if (ever_init)
    {
        return;
    }
    qDebug() << "QSqlDatabase::addDatabase";
    auto bsb{QSqlDatabase::addDatabase("QSQLITE")};
    bsb.setDatabaseName(":/db/bsb.db");
    bsb.setConnectOptions("QSQLITE_OPEN_READONLY;QSQLITE_USE_QT_VFS");
    bsb.open();
    ever_init = true;
}