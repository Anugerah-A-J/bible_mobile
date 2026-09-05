#include "loader.h"
#include "book_widget.h"

#include <QFile>
#include <QRegularExpression>
#include <QSqlDatabase>
#include <QSqlError>
#include <QThread>
#include <QUrl>

Loader::Loader() : ever_init{false}, ever_emit_books_loaded{false} {}

void Loader::load_ot()
{
    QString ot{""};
    QString nt{""};
    std::vector<QString> books;
    std::vector<int> chapters;
    load_books(ot, nt, books, chapters);
    emit ot_loaded(ot, nt, books, chapters);
}

void Loader::load_nt()
{
    QString ot{""};
    QString nt{""};
    std::vector<QString> books;
    std::vector<int> chapters;
    load_books(ot, nt, books, chapters);
    emit nt_loaded(ot, nt, books, chapters);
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
                if (a.contains(':'))
                {
                    a = QString("<a href=\"%2\">%1</a>")
                            .arg(a)
                            .arg(a.replace(QRegularExpression(" +(\\d+):"),
                                           "/\\1/"));
                }
                else
                {
                    a = QString("<a href=\"%2\">%1</a>")
                            .arg(a)
                            .arg(a.replace(QRegularExpression(" +(\\d+)"),
                                           "/\\1"));
                }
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
                        <a href="https://www.google.com/search?q=%1+mean" style="font-size:x-large; text-decoration:none">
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
    emit verses_loaded(book, chapter, content, scroll_to_verse, max_verse);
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
    auto bsb{QSqlDatabase::addDatabase("QSQLITE")};
    bsb.setDatabaseName(":/db/bsb.db");
    bsb.setConnectOptions("QSQLITE_OPEN_READONLY;QSQLITE_USE_QT_VFS");
    if (!bsb.open())
    {
        qDebug() << "Opening bsb.db fail: " << bsb.lastError();
        return;
    }
    qDebug() << "Opening bsb.db success";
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
        // qDebug() << QString("book: %1").arg(book);
        footnote.replace(QRegularExpression(
                             QString("(%1) +(\\d+):(\\d+)(–?\\d*)").arg(book)),
                         "<a href=\"\\1/\\2/\\3\">\\1 \\2:\\3\\4</a>");
    }
    // qDebug() << QString("footnote: %1").arg(footnote);
    return footnote;
}

void Loader::load_books(QString &ot_content, QString &nt_content,
                        std::vector<QString> &books, std::vector<int> &chapters)
{
    init();
    if (ever_emit_books_loaded)
    {
        return;
    }
    QSqlQuery query{
        "PRAGMA temp_store = MEMORY;"}; // this is mandatory before using group
                                        // by or order by. Call only once
    query.exec(R"sql(
        SELECT
            MAX("Sort") AS "Sort",
            MAX("Language") AS "Language",
            "Book",
            MAX("Chapter") AS "Chapter"
        FROM "bsb"
        GROUP BY "Book"
        ORDER BY "Sort";
    )sql");
    if (!query.isValid())
    {
        // qDebug() << query.lastError();
    }
    QString book;
    while (query.next())
    {
        book = query.value(2).toString();
        books.emplace_back(book);
        // qDebug() << QString("books.emplace_back(%1)").arg(book);
        if (query.value(1).toString() == "Hebrew")
        {
            ot_content.append(
                QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                    .arg(book));
        }
        else
        {
            nt_content.append(
                QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                    .arg(book));
        }
        chapters.push_back(query.value(3).toInt());
    }
    // QThread::sleep(1);
    ever_emit_books_loaded = true;
}