#include "loader.h"
#include "book_widget.h"

#include <QFile>
#include <QRegularExpression>
#include <QSqlDatabase>
#include <QSqlError>
#include <QThread>
#include <QUrl>

Loader::Loader() : ever_init{false}, ever_emit_books_loaded{false} {}

void Loader::load_books()
{
    QString html{""};
    std::vector<QString> books;
    std::vector<int> chapters;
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
    // if (!query.isValid())
    // {
    //     qDebug() << query.lastError();
    // }
    QString book;
    auto line_inserted{false};
    while (query.next())
    {
        book = query.value(2).toString();
        // qDebug() << book;
        books.emplace_back(book);
        if (query.value(1).toString() == "Greek" && !line_inserted)
        {
            html.append("<hr>");
            line_inserted = true;
        }
        html.append(QString("<h1 align=\"center\"><a href=\"%1\">%1</a></h1>")
                        .arg(book));
        chapters.push_back(query.value(3).toInt());
    }
    // QThread::sleep(1);
    ever_emit_books_loaded = true;
    emit books_loaded(html, books, chapters);
    qDebug() << "Emit books loaded";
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

void Loader::load_chapter(const QString &book, int chapter)
{
    QSqlQuery query{QString(R"sql(
        SELECT "Verse", "Hdg", "Crossref", "BSB", "footnotes"
        FROM "bsb"
        WHERE "Book" = '%1' AND "Chapter" = '%2';
    )sql")
                        .arg(book)
                        .arg(chapter)};

    QString html{"<table border=\"0\">"};
    QString verse, prev_hdg;
    int prev_verse{0};
    while (query.next())
    {
        auto hdg{query.value(1).toString().trimmed()};
        hdg.replace(QRegularExpression("<p class=\\|hdg\\|>(.*)"),
                    R"(
                    <tr>
                        <td colspan="2">
                            <h1 align="center">
                                <a name="hdg\1"></a>\1
                            </h1>
                        </td>
                    </tr>
                    )")
            .replace(QRegularExpression("<p class=\\|subhdg\\|>(.*)"),
                     R"(
                    <tr>
                        <td colspan="2">
                            <h2 align="center">
                                <a name="subhdg\1"></a>\1
                            </h2>
                        </td>
                    </tr>
                    )");
        if (hdg != prev_hdg)
        {
            if (prev_verse != 0)
            {
                html.append("<tr></tr>");
            }
            html.append(hdg);
            prev_hdg = hdg;
            auto crossref{query.value(2).toString().trimmed().split(", ")};
            if (!crossref.front().isEmpty())
            {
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
                html.append(QString(R"(
                    <tr>
                        <td colspan="2">
                            <p align="center" style="font-size:x-large">
                                %1
                            </p>
                        </td>
                    </tr>
                )")
                                .arg(crossref.join(", ")));
            }
            html.append("<tr></tr>");
        }
        auto verse{query.value(0).toInt()};
        if (verse != prev_verse)
        {
            if (prev_verse != 0)
            {
                html.append("</td></tr>");
            }
            html.append(QString(R"(
                <tr>
                    <td width="0" style="white-space:nowrap">
                        <a name="%3" style="font-size:large" href="translation/%1/%2/%3">
                            %3</a>
                    </td>
                    <td align="justify" style="font-size:x-large">
            )")
                            .arg(book)
                            .arg(chapter)
                            .arg(verse));
            prev_verse = verse;
        }
        auto word{query.value(3)
                      .toString()
                      .remove(QRegularExpression("(\\[|\\]|vvv|-|. . .|{|})"))
                      .trimmed()};
        if (!word.isEmpty())
        {
            html.append(word);
            if (word.back() != u'—')
            {
                html.append(' ');
            }
        }
        auto footnote{to_footnote(query.value(4).toString().trimmed())};
        if (!footnote.isEmpty())
        {
            html.append(
                QString(
                    "<span style=\"font-size:large; color:gray\">%1</span> ")
                    .arg(footnote));
        }
    }
    html.append("</tr></table>");
    emit chapter_loaded(html);
}

void Loader::load_verse(const QString &book, int chapter, int verse)
{
    QSqlQuery query{QString(R"sql(
        SELECT "Original", "Translit", "Parsing", "BSB", "Language", "Str"
        FROM "bsb"
        WHERE "Book" = '%1' AND "Chapter" = %2 AND "Verse" = %3;
    )sql")
                        .arg(book)
                        .arg(chapter)
                        .arg(verse)};
    QString html;
    while (query.next())
    {
        html.append(QString(R"(
             <table>
                <tr>
                    <td align="left" width="50%">
                        <a href="%5/%6" style="font-size:x-large; text-decoration:none">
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
                    </td>
                </tr>
            </table>
        )")
                        .arg(query.value(0).toString().trimmed())
                        .arg(query.value(1).toString().trimmed())
                        .arg(query.value(2).toString().trimmed())
                        .arg(query.value(3).toString().trimmed())
                        .arg(query.value(4).toString().trimmed())
                        .arg(query.value(5).toString().trimmed()));
    }
    emit verse_loaded(html);
}

void Loader::load_word(const QString &language, int strong)
{
    auto greek{false};
    auto table = (greek = language == "Greek") ? "tbesg" : "tbesh";
    QSqlQuery query{QString(R"sql(
        SELECT *
        FROM "%1"
        WHERE "Strong" = %2;
    )sql")
                        .arg(table)
                        .arg(strong)};
    QString html;
    QString original;
    QString translit;
    QString lang;
    QString type;
    QString gender;
    QString extra;
    QString gloss;
    QStringList meaning_lst;
    QRegularExpressionMatch re_match;
    QString meaning;
    while (query.next())
    {
        meaning.clear();
        if (greek)
        {
            original    = query.value(2).toString().trimmed();
            translit    = query.value(3).toString().trimmed();
            lang        = query.value(4).toString().trimmed();
            type        = query.value(5).toString().trimmed();
            gender      = query.value(6).toString().trimmed();
            extra       = query.value(7).toString().trimmed();
            gloss       = query.value(1).toString().trimmed();
            meaning_lst = query.value(8).toString().split(
                QRegularExpression("(<br>|<BR />)"), Qt::SkipEmptyParts);
            std::array res{
                QRegularExpression(R"((__\d\.(?:\s*\d\.)?)(.*))"),
                QRegularExpression(R"((__\([a-gw](?:\) \((?:a|ith))?\))(.*))"),
                QRegularExpression(R"((__(?:I{1,3}|IV|VI?)\.)(.*))"),
                QRegularExpression(R"((__\(i+\))(.*))"),
            };
            std::vector<const QRegularExpression *> parent_re{nullptr};
            // if these twos aren't initialized to nullptr, ol can be not
            // appended to meaning even with identical meaning_lst
            const QRegularExpression *prev_re{nullptr};
            const QRegularExpression *curr_re{nullptr};
            for (auto &a : meaning_lst)
            {
                // for (const auto &[key, value] : books)
                // {
                //     a.replace(
                //         QRegularExpression(
                //             QString(
                //                 R"(<ref='%1\.(\d+)\.(\d+)[^\d']*'>([^<]+)</ref>)")
                //                 .arg(key)),
                //         QString(R"(<a href="%1/\1/\2">\3</a>)").arg(value));
                // }
                qDebug() << a;
                curr_re = nullptr;
                for (const auto &re : res)
                {
                    re_match = re.match(a);
                    if (re_match.hasMatch())
                    {
                        curr_re = &re;
                        break;
                    }
                }
                if (curr_re)
                {
                    if (curr_re != prev_re)
                    {
                        if (curr_re != parent_re.back())
                        {
                            switch (curr_re - &res.at(0))
                            {
                            case 0:
                                meaning.append("<ol>");
                                qDebug() << "<ol>";
                                break;
                            case 1:
                                meaning.append("<ol type=\"a\">");
                                qDebug() << "<ol type=\"a\">";
                                break;
                            case 2:
                                meaning.append("<ol type=\"I\">");
                                qDebug() << "<ol type=\"I\">";
                                break;
                            case 3:
                                meaning.append("<ol type=\"i\">");
                                qDebug() << "<ol type=\"i\">";
                                break;
                            }
                            parent_re.push_back(prev_re);
                        }
                        else
                        {
                            meaning.append("</ol>");
                            qDebug() << "</ol>";
                            parent_re.pop_back();
                        }
                    }
                    meaning.append(QString("<li>%1</li>")
                                       .arg(re_match.captured(2).trimmed()));
                    qDebug() << QString("<li>%1</li>")
                                    .arg(re_match.captured(2).trimmed());
                    prev_re = curr_re;
                }
                else
                {
                    meaning.append(a.trimmed());
                    qDebug() << a.trimmed();
                }
            }
        }
        else
        {
            original    = query.value(1).toString().trimmed();
            translit    = query.value(2).toString().trimmed();
            lang        = query.value(3).toString().trimmed();
            type        = query.value(4).toString().trimmed();
            gender      = query.value(5).toString().trimmed();
            extra       = query.value(6).toString().trimmed();
            gloss       = query.value(7).toString().trimmed();
            meaning_lst = query.value(8).toString().split(
                "<br>", Qt::SkipEmptyParts, Qt::CaseInsensitive);
            QRegularExpression re{"([0-9a-zA-Z]+)\\)(.*)"};
            auto prev_prefix_len{0};
            auto curr_prefix_len{0};
            for (const auto &a : meaning_lst)
            {
                re_match = re.match(a);
                if (re_match.hasMatch())
                {
                    curr_prefix_len = re_match.captured(1).length();
                    if (prev_prefix_len < curr_prefix_len)
                    {
                        if (curr_prefix_len % 2)
                        {
                            meaning.append("<ol>");
                        }
                        else
                        {
                            meaning.append("<ol type=\"a\">");
                        }
                    }
                    if (prev_prefix_len > curr_prefix_len)
                    {
                        meaning.append("</ol>");
                    }
                    prev_prefix_len = curr_prefix_len;
                    meaning.append(QString("<li>%1</li>")
                                       .arg(re_match.captured(2).trimmed()));
                }
                else
                {
                    meaning.append(a.trimmed());
                }
            }
        }
        meaning.append("</ol>");
        // html.append(QString(R"(
        //     <h1 align="center">%1</h1>
        //     <h2 align="center" style="color:gray">%2</h2>
        //     <p align="center" style="font-size:x-large;
        //     color:gray">%3:%4-%5-%6</p> <h2 align="center">%7</h2> <p
        //     align="justify" style="font-size:x-large">%8</p>
        // )")
        //                 .arg(original)
        //                 .arg(translit)
        //                 .arg(lang)
        //                 .arg(type)
        //                 .arg(gender)
        //                 .arg(extra)
        //                 .arg(gloss)
        //                 .arg(meaning));
        html.append(QString(R"(
            <h2 align="center" style="color:gray">%2</h2>
            <p align="center" style="font-size:x-large; color:gray">%3:%4-%5-%6</p>
            <h2 align="center">%7</h2>
            <p style="font-size:x-large">%8</p>
        )")
                        .arg(translit)
                        .arg(lang)
                        .arg(type)
                        .arg(gender)
                        .arg(extra)
                        .arg(gloss)
                        .arg(meaning));
    }
    emit word_loaded(
        QString("%1%2 %3").arg(language.front()).arg(strong).arg(original),
        html);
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
        footnote.replace(
            QRegularExpression(
                QString("(%1) +(\\d+):(\\d+)(–?\\d*)").arg(book)),
            "<a href=\"\\1/\\2/\\3\" style=\"color:gray\">\\1 \\2:\\3\\4</a>");
    }
    // qDebug() << QString("footnote: %1").arg(footnote);
    return footnote;
}