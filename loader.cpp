#include "loader.h"
#include "book_widget.h"

#include <QRegularExpression>
#include <QSqlDatabase>
#include <QThread>
#include <QUrl>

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
    QString content, ot_book;
    std::vector<QString> ot_books;
    while (query.next())
    {
        ot_book = query.value(0).toString();
        ot_books.emplace_back(ot_book);
        content.append(
            QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                .arg(ot_book));
    }
    ever_emit_ot_books_loaded = true;
    // QThread::sleep(1);
    emit ot_books_loaded(content, ot_books);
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
    QString content, nt_book;
    std::vector<QString> nt_books;
    while (query.next())
    {
        nt_book = query.value(0).toString();
        nt_books.emplace_back(nt_book);
        content.append(
            QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                .arg(nt_book));
    }
    ever_emit_nt_books_loaded = true;
    // QThread::sleep(1);
    emit nt_books_loaded(content, nt_books);
}

void Loader::finding_max_chapter(const QUrl &book)
{
    QSqlQuery query{QString(R"sql(
        SELECT MAX("Chapter") FROM "bsb" WHERE "Book" = '%1';
    )sql")
                        .arg(book.toString())};
    query.next();
    emit max_chapter_found(query.value(0).toInt());
    qDebug()
        << QString("emit max_chapter_found(%1)").arg(query.value(0).toInt());
}

void Loader::finding_max_verse(const QString &book, int chapter)
{
    QSqlQuery query{QString(R"sql(
        SELECT MAX("Verse") FROM "bsb" WHERE "Book" = '%1' AND "Chapter" = '%2';
    )sql")
                        .arg(book)
                        .arg(chapter)};
    query.next();
    emit max_verse_found(query.value(0).toInt());
}

void Loader::load_verses_1(const QString &book, int chapter,
                           int scroll_to_verse, int max_verse)
{
    auto book_and_chapter_text{
        QString("<h1 align=\"center\">%1 %2</h1>").arg(book).arg(chapter)};

    QSqlQuery query{QString(R"sql(
        SELECT "Book", "Chapter", "Verse", "Hdg", "Crossref", "Original", "Translit", "Parsing", "BSB", "footnotes"
        FROM "bsb"
        WHERE "Book" = '%1' AND "Chapter" = '%2';
    )sql")
                        .arg(book)
                        .arg(chapter)};

    QString content, prev_hdg;
    int prev_verse{0};
    while (query.next())
    {
        auto hdg{query.value(3).toString().trimmed()};
        hdg.replace(QRegularExpression("<p class=\\|hdg\\|>(.*)"),
                    "<h1 align=\"center\">\\1</h1>");
        hdg.replace(QRegularExpression("<p class=\\|subhdg\\|>(.*)"),
                    "<h2 align=\"center\">\\1</h2>");
        if (hdg != prev_hdg)
        {
            content.append(hdg);
            prev_hdg = hdg;
            auto crossref{query.value(4).toString().trimmed().split(", ")};
            for (auto &a : crossref)
            {
                a = QString("<a href=\"%2\">%1</a>")
                        .arg(a)
                        .arg(a.replace(QRegularExpression(" +(\\d+):"),
                                       "/\\1/"));
                qDebug() << QString("a: %1").arg(a);
            }
            content.append(QString(R"(
                <p align="center" style="font-size:x-large">
                    %1
                </p>
            )")
                               .arg(crossref.join(", ")));
        }
        auto verse{query.value(2).toInt()};
        if (verse != prev_verse)
        {
            content.append(QString(R"(
                <p align="center" style="font-size:xx-large">
                    <a name="%1"></a>
                    %1
                </p>
            )")
                               .arg(verse));
            prev_verse = verse;
        }
        content.append(
            QString(R"(
             <table>
                <tr>
                    <td align="left" width="50%">
                        <a href="https://www.google.com/search?q=%1+mean" style="font-size:x-large">
                            %1
                        </a>
                        <br>
                        <span style="font-size:large; color:gray">
                            %2<br>%3
                        </span>
                    </td>
                    <td width="50%">
                        <span style="font-size:x-large">
                            %4
                        </span>
                        <br>
                        <span style="font-size:large; color:gray">
                            %5
                        </span>
                    </td>
                </tr>
            </table>
        )")
                .arg(query.value(5).toString().trimmed())
                .arg(query.value(6).toString().trimmed())
                .arg(query.value(7).toString().trimmed())
                .arg(query.value(8).toString().trimmed())
                .arg(to_footnote(query.value(9).toString().trimmed())));
    }
    emit verses_loaded(book_and_chapter_text, content, scroll_to_verse,
                       max_verse);
}

void Loader::load_verses_2(const QString &book, int chapter,
                           int scroll_to_verse)
{
    QSqlQuery query{QString(R"sql(
        SELECT MAX("Verse") FROM "bsb" WHERE "Book" = '%1' AND "Chapter" = '%2';
    )sql")
                        .arg(book)
                        .arg(chapter)};
    query.next();
    load_verses_1(book, chapter, scroll_to_verse, query.value(0).toInt());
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

QString Loader::to_footnote(const QString &raw_footnote) const
{
    if (raw_footnote.isEmpty())
    {
        return {};
    }
    QString footnote = raw_footnote;
    for (auto &book : BookWidget::get_books())
    {
        qDebug() << QString("book: %1").arg(book);
        footnote.replace(QRegularExpression(
                             QString("(%1) +(\\d+):(\\d+)(–?\\d*)").arg(book)),
                         "<a href=\"\\1/\\2/\\3\">\\1 \\2:\\3\\4</a>");
    }
    qDebug() << QString("footnote: %1").arg(footnote);
    return footnote;
}