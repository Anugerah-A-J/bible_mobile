#ifndef LOADER_H
#define LOADER_H

#include <QObject>
#include <QSqlQuery>

class Loader : public QObject
{
    Q_OBJECT
public:
    Loader();

    void load_ot_books();
    void load_nt_books();
signals:
    void ot_books_loaded(const QString &html,
                         const std::vector<QString> &books);
    void nt_books_loaded(const QString &html,
                         const std::vector<QString> &books);

private:
    void init();

    bool ever_init;
    bool ever_emit_ot_books_loaded;
    bool ever_emit_nt_books_loaded;
};

#endif