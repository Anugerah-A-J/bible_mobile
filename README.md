set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
QSQLITE

```
sqlite3 db/bsb.db
.open db/bsb.db

.read schema.sql
.import --csv --skip 1 bsb.tsv bsb --colsep "\t"
.import --csv --skip 1 tbesh.tsv tbesh --colsep "\t"
.import --csv --skip 1 tbesg.tsv tbesg --colsep "\t"
```

weird bug: pressing back key at book widget triggers exit. This only happens when book widget is shown for the first time since the app is started

[x] handle hdg and subhdg
[x] add bar for showing book and chapter at verse widget
[x] add bar for showing hdg at verse widget
    canceled in order to force reader to seek hdg and read previous verse to get the context
[x] add bar for showing current verse number
[x] handle crossref link
[x] handle back from crossref link
[x] handle footnotes link
[x] handle original word link
[x] multithreading
[x] prev and next button
[x] Hebrews 11
    D/default : "a: <a href=\"John/1/1–5\">John 1:1–5</a>"
    D/default : "a: <a href=\"Genesis 4–9\">Genesis 4–9</a>"
[x] update numpadwidget when stack overflows
[x] titlebar in bookwidget
[x] calibrate for edge to edge and make book widget text unselectable
[x] versewidget show in all english
[x] erase
    [
    ]
    . . .
    vvv
    \-
[x] translation widget show the translation table
[x] add strong number to bsb tsv
[x] create tbesh tsv
[x] create tbesg tsv
[x] update db
[x] format tbesh meaning using list
[ ] format tbesg meaning using list
    [x] `(<br>|<BR />)`
    [x] `__1\.\s1\.` __1. 1. -> 1.
    [x] `__[0-9]\.\s*[0-9]\.`
    [x] `__[0-9]\.`
    [x] __(a) (a) -> a.
    [x] `__\([a-g]\)`
    [x] __(with) -> x.
    [x] `__I+.` max __VI
    [x] `__\(i+\)`
    [x] don't justify cause its ugly at deep nested list item
    [x] move original to title bar
[ ] tbesg meaning link to verse
    [ ] `(?<!_)_(?!_)` Act_2:19
    [ ] `<ref='Exo.4.14'>Exo.4:14</ref>` -> `<a href="Exodus/4/14">Exo.4:14</a>`
    [ ] `<ref='Heb.5.4; 7.11; 9.4'>Heb.5:4, 7:11, 9:4</ref>` -> `<a href="Hebrew/5/4">Heb.5.4</a>, <a href="Hebrew/7/11">Heb.7.11</a>, <a href="Hebrew/9/4">Heb.9.4</a>`

Implements current verse bar using anchorat. The problems are:

1. Trigger skip when scrolling too fast
2. Flipping when scrolling up at the trigger area

Fail at populating the vector (always 0)

Genesis 2:24 for checking

```cpp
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
```
