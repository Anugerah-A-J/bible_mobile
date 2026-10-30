#include "loader.h"
#include "book_widget.h"

#include <QFile>
#include <QRegularExpression>
#include <QSqlDatabase>
#include <QSqlError>
#include <QThread>
#include <QUrl>

Loader::Loader() : ever_init{false}, ever_emit_books_loaded{false}
{
    for (const auto &[key, value] : books)
    {
        books_pattern.append(key);
        books_pattern.append('|');
    }
    books_pattern.removeLast();
}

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
        html.append(
            QString(
                "<h1 align=\"center\"><a href=\"%1\" name=\"%1\">%1</a></h1>")
                .arg(book));
        chapters.push_back(query.value(3).toInt());
    }
    // QThread::sleep(1);
    ever_emit_books_loaded = true;
    emit books_loaded(html, books, chapters);
    // qDebug() << "Emit books loaded";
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
        hdg.replace(QRegularExpression("<p class=\\|hdg\\|>([^<]*)"),
                    R"(
                    <tr>
                        <td colspan="2">
                            <h1 align="center">
                                <a name="hdg\1"></a>\1
                            </h1>
                        </td>
                    </tr>
                    )")
            .replace(QRegularExpression("<p class=\\|subhdg\\|>([^<]*)"),
                     R"(
                    <tr>
                        <td colspan="2">
                            <h2 align="center">
                                <a name="subhdg\1"></a>\1
                            </h2>
                        </td>
                    </tr>
                    )")
            .replace(QRegularExpression("<p class=\\|ihdg\\|>([^<]*)"),
                     R"(
                    <tr>
                        <td colspan="2">
                            <h2 align="center">
                                <a name="subhdg\1"></a><i>\1</i>
                            </h2>
                        </td>
                    </tr>
                    )")
            .replace(QRegularExpression("<p class=\\|acrostic\\|>([^<]*)"),
                     R"(
                    <tr>
                        <td colspan="2">
                            <h2 align="center">
                                <a name="subhdg\1"></a>\1
                            </h2>
                        </td>
                    </tr>
                    )")
            .remove("<p class=|list2|>")
            .remove(QRegularExpression("<p class=\\|pshdg\\|>$"))
            .replace(QRegularExpression("<p class=\\|pshdg\\|>([^<]*)"),
                     R"(
                    <tr>
                        <td colspan="2">
                            <h2 align="center">
                                <a name="subhdg\1"></a>\1
                            </h2>
                        </td>
                    </tr>
                    )")
            .replace(QRegularExpression("<p class=\\|suphdg\\|>([^<]*)"),
                     R"(
                    <tr>
                        <td colspan="2">
                            <h2 align="center">
                                <a name="subhdg\1"></a>\1
                            </h2>
                        </td>
                    </tr>
                    )")
            .remove("<p class=|tab1stline|>")
            .remove("<span class=|red|>");
        auto verse{query.value(0).toInt()};
        if (hdg != prev_hdg && hdg != "")
        {
            if (prev_verse != 0)
            {
                html.append("<tr></tr>");
            }
            html.append(hdg);
            auto crossrefs{
                query.value(2).toString().split(',', Qt::SkipEmptyParts)};
            // qDebug() << crossrefs;
            if (!crossrefs.isEmpty())
            {
                for (auto &crossref : crossrefs)
                {
                    crossref = crossref.trimmed();
                    if (crossref.contains(':'))
                    {
                        crossref =
                            QString("<a href=\"%2\">%1</a>")
                                .arg(crossref)
                                .arg(crossref.replace(
                                    QRegularExpression(" +(\\d+):"), "/\\1/"));
                    }
                    else
                    {
                        crossref =
                            QString("<a href=\"%2\">%1</a>")
                                .arg(crossref)
                                .arg(crossref.replace(
                                    QRegularExpression(" +(\\d+)"), "/\\1"));
                    }
                    // qDebug() << QString("a: %1").arg(a);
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
                                .arg(crossrefs.join(", ")));
            }
            html.append("<tr></tr>");
            prev_hdg = hdg;
            if (verse == prev_verse)
            {
                if (prev_verse != 0)
                {
                    html.append("</td></tr>");
                }
                html.append(R"(
                    <tr>
                        <td width="0" style="white-space:nowrap"></td>
                        <td align="justify" style="font-size:x-large">
                )");
            }
        }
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
        auto word{
            query.value(3)
                .toString()
                .remove("<span class=|reftext|><a href=|#|><b>1</b></a></span>")
                .remove(QRegularExpression(
                    "(\\[|\\]|vvv|(?<!\\w)-(?!\\w)|\\. \\. \\.|{|})"))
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
    if (prev_verse == 0)
    {
        html.append(QString(R"(
            <tr>
                <td colspan="2">
                    <h1 align="center">
                        Can't found verses for %1 %2
                    </h1>
                </td>
            </tr>
            )")
                        .arg(book)
                        .arg(chapter));
    }
    html.append("</tr></table>");
    emit chapter_loaded(html, prev_verse);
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
        auto language{query.value(4).toString().trimmed()};
        if (language == "Greek")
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
                            .arg(language)
                            .arg(query.value(5).toString().trimmed()));
        }
        else
        {
            html.append(QString(R"(
                 <table>
                    <tr>
                        <td width="50%">
                            <span style="font-size:x-large">
                                %4
                            </span>
                        </td>
                        <td align="left" width="50%">
                            <a href="%5/%6" style="font-size:x-large; text-decoration:none">
                                %1
                            </a>
                            <br>
                            <span style="font-size:large; color:gray">
                                %2<br>%3
                            </span>
                        </td>
                    </tr>
                </table>
            )")
                            .arg(query.value(0).toString().trimmed())
                            .arg(query.value(1).toString().trimmed())
                            .arg(query.value(2).toString().trimmed())
                            .arg(query.value(3).toString().trimmed())
                            .arg(language)
                            .arg(query.value(5).toString().trimmed()));
        }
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
    QStringList meaning_lines;
    QRegularExpressionMatch re_match;
    QString meaning;
    while (query.next())
    {
        meaning.clear();
        if (greek)
        {
            original      = query.value(2).toString().trimmed();
            translit      = query.value(3).toString().trimmed();
            lang          = query.value(4).toString().trimmed();
            type          = query.value(5).toString().trimmed();
            gender        = query.value(6).toString().trimmed();
            extra         = query.value(7).toString().trimmed();
            gloss         = query.value(1).toString().trimmed();
            meaning_lines = query.value(8).toString().split(
                QRegularExpression("(<br>|<BR />)"), Qt::SkipEmptyParts);
            QRegularExpression re{"__(\\d\\.|[A-Z]+\\.|\\([a-z]+\\))([^_]*)"};
            meaning.append("<dl style=\"font-size:x-large\">");
            for (auto &meaning_line : meaning_lines)
            {
                // qDebug() << meaning_line;
                meaning_line = format_link(meaning_line);
                re_match     = re.match(meaning_line);
                if (re_match.hasMatch())
                {
                    meaning.append(QString(R"(
                        <dt>%1</dt>
                        <dd align="justify">%2</dd>
                    )")
                                       .arg(re_match.captured(1).trimmed())
                                       .arg(re_match.captured(2).trimmed()));
                    // qDebug() << re_match.captured(1).trimmed();
                }
                else
                {
                    meaning.append(QString(R"(
                        <dt align="justify">%1</dt>
                    )")
                                       .arg(meaning_line.trimmed()));
                    // qDebug() << meaning_line.trimmed();
                }
            }
            meaning.append("</dl>");
            html.append(QString(R"(
                <h2 align="center" style="color:gray">%1</h2>
                <p align="center" style="font-size:x-large; color:gray">%2:%3-%4-%5</p>
                <h2 align="center">%6</h2>
                %7
            )")
                            .arg(translit)
                            .arg(lang)
                            .arg(type)
                            .arg(gender)
                            .arg(extra)
                            .arg(gloss)
                            .arg(meaning));
        }
        else
        {
            original      = query.value(1).toString().trimmed();
            translit      = query.value(2).toString().trimmed();
            lang          = query.value(3).toString().trimmed();
            type          = query.value(4).toString().trimmed();
            gender        = query.value(5).toString().trimmed();
            extra         = query.value(6).toString().trimmed();
            gloss         = query.value(7).toString().trimmed();
            meaning_lines = query.value(8).toString().split(
                "<br>", Qt::SkipEmptyParts, Qt::CaseInsensitive);
            QRegularExpression re{"([0-9a-zA-Z]+)\\)(.*)"};
            auto prev_prefix_len{0};
            auto curr_prefix_len{0};
            for (const auto &a : meaning_lines)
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
            meaning.append("</ol>");
            html.append(QString(R"(
                <h2 align="center" style="color:gray">%1</h2>
                <p align="center" style="font-size:x-large; color:gray">%2:%3-%4-%5</p>
                <h2 align="center">%6</h2>
                <p style="font-size:x-large">%7</p>
            )")
                            .arg(translit)
                            .arg(lang)
                            .arg(type)
                            .arg(gender)
                            .arg(extra)
                            .arg(gloss)
                            .arg(meaning));
        }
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

QString Loader::format_link(const QString &raw_meaning_line) const
{
    static const QRegularExpression re{R"(<ref='([^']+)'>([^<]+)</ref>)"};

    QString meaning_line;
    int last_pos{0};

    QRegularExpressionMatchIterator it = re.globalMatch(raw_meaning_line);
    while (it.hasNext())
    {
        QRegularExpressionMatch match = it.next();
        meaning_line.append(
            raw_meaning_line.mid(last_pos, match.capturedStart() - last_pos));

        auto href{match.captured(1)};
        meaning_line.append(format_link(href, match.captured(2)));

        last_pos = match.capturedEnd();
    }
    meaning_line.append(raw_meaning_line.mid(last_pos));

    return meaning_line;
}

QString Loader::format_link(const QString &href, const QString &content) const
{
    constexpr auto chapter_pattern{"\\d+"};
    constexpr auto separator_pattern{"(?:\\.|:)"};
    constexpr auto verse_pattern{"\\d+(?:ff)?(?:-\\d+(?::\\d+)?)?|-\\d+"};
    constexpr auto chapter_verse_separator_pattern{
        "(?:[, ]|(?<=[^b]);|(?<=\\d)b|(?<=ff)\\.)"};
    auto book_match{QRegularExpression(
                        QString("(%1)\\.(%2(?:%3%4)?(?:%5+%2(?:%3%4)?)*)[.;:]*")
                            .arg(books_pattern)
                            .arg(chapter_pattern)
                            .arg(separator_pattern)
                            .arg(verse_pattern)
                            .arg(chapter_verse_separator_pattern))
                        .match(href)};
    if (!book_match.hasMatch())
    {
        auto out{QString("<ref='%1'>%2</ref>").arg(href, content)};
        // qDebug() << out;
        return out;
    }

    auto full_book{books.at(book_match.captured(1))};

    auto chapters_verses{book_match.captured(2).split(
        QRegularExpression(chapter_verse_separator_pattern),
        Qt::SkipEmptyParts)};

    QRegularExpression chapter_verse_re{QString("(%1)(?:%2(%3))?")
                                            .arg(chapter_pattern)
                                            .arg(separator_pattern)
                                            .arg(verse_pattern)};

    if (chapters_verses.size() == 1)
    {
        auto match{chapter_verse_re.match(chapters_verses.first())};
        // qDebug() << match; // ERROR: separator between chapter and verse
        //                    // included in matched verse
        if (match.hasMatch())
        {
            auto chapter{match.captured(1)};
            auto verse{match.captured(2)};
            if (verse.isNull())
            {
                auto out{QString("<a href=\"%1/%2\">%3</a>")
                             .arg(full_book, chapter, content)};
                // qDebug() << out;
                return out;
            }
            auto out{QString("<a href=\"%1/%2/%3\">%4</a>")
                         .arg(full_book, chapter, verse, content)};
            // qDebug() << out;
            return out;
        }
    }

    // qDebug() << href;
    // qDebug() << book_match;
    // qDebug() << full_book;
    // qDebug() << chapters_verses;

    QStringList links;
    QString curr_chap;

    for (const auto &chapter_verse : chapters_verses)
    {
        auto match{chapter_verse_re.match(
            chapter_verse)}; // ERROR: separator between chapter and verse
        // included in matched verse
        // qDebug() << match;
        QString verse;
        // qDebug() << match.hasMatch();
        // if (match.hasMatch())
        if (auto captured_verse = match.captured(2); !captured_verse.isNull())
        {
            curr_chap = match.captured(1);
            verse     = match.captured(2);
        }
        else
        {
            verse = chapter_verse;
        }

        if (!curr_chap.isEmpty())
        {
            if (verse.isNull())
            {
                links.append(
                    QString("<a href=\"%1\">%2</a>")
                        .arg(QString("%1/%2").arg(full_book, curr_chap),
                             QString("%1.%2").arg(book_match.captured(1),
                                                  curr_chap)));
            }
            else
            {
                links.append(QString("<a href=\"%1\">%2</a>")
                                 .arg(QString("%1/%2/%3")
                                          .arg(full_book, curr_chap, verse),
                                      QString("%1.%2.%3")
                                          .arg(book_match.captured(1),
                                               curr_chap, verse)));
            }
        }
    }

    return links.isEmpty() ? QString("<ref='%1'>%2</ref>").arg(href, content)
                           : links.join(", ");
}