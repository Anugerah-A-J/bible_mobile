set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
QSQLITE

```
.open db/bsb.db
.read schema.sql
.import --csv --skip 1 bsb.tsv bsb --colsep "\t"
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
[-] prev and next button
    [x] layouting
    [ ] connecting
        [ ] caching max chapter in BookWidget
        [ ] integrate to VerseWidget navigation stack
[ ] format footnotes link
[ ] format original word link

Implements current verse bar using anchorat. The problems are:
1. Trigger skip when scrolling too fast
2. Flipping when scrolling up at the trigger area

Fail at populating the vector (always 0)

```cpp
a = QString("<a href=\"%2\">%1</a>")
                        .arg(a)
                        .arg(a.replace(QRegularExpression(" +(\\d+):"),
                                       "/\\1/"));
```
Genesis 2:24 for checking