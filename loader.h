#ifndef LOADER_H
#define LOADER_H

#include <QObject>
#include <QSqlQuery>

class Loader : public QObject
{
    Q_OBJECT
public:
    void load_ot_books();
    void load_nt_books();
signals:
    void ot_books_loaded(QSqlQuery &query);
    void nt_books_loaded(QSqlQuery &query);

private:
    void init();
};

#endif