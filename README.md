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
    [x] use flat justified definition list in tbesg meaning
    [x] move original to title bar
[ ] tbesg meaning link to verse
    [ ] `(?<!_)_(?!_)` Act_2:19
    [ ] `<ref='Exo.4.14'>Exo.4:14</ref>` -> `<a href="Exodus/4/14">Exo.4:14</a>`
    [ ] `<ref='Heb.5.4; 7.11; 9.4'>Heb.5:4, 7:11, 9:4</ref>` -> `<a href="Hebrew/5/4">Heb.5.4</a>, <a href="Hebrew/7/11">Heb.7.11</a>, <a href="Hebrew/9/4">Heb.9.4</a>`
    [x] href and content still wrong
[x] update numpad widget book when book changed
[x] add change verse button
[x] update numpad widget and book widget only right before entering them
[x] numpad widget go back still buggy
[x] goto verse from word widget not validated so its possible to load nothing
[x] cache chapter widget html like verse widget is necessary
[ ] cache word widget html like verse widget?
[ ] adding go forward button?

hdg:
<!--
<p class=\|acrostic\|>
<p class=\|ihdg\|>
<p class=\|list2\|>
<p class=\|pshdg\|>
psalms 1:1
habakkuk 3:19
<p class=\|suphdg\|>
<p class=\|tab1stline\|>
<span class=\|red\|>
-->
[“]
[“]

hdg_label flickering because scrollbar value change when hdg_label height change and its not emitted in rangeChanged. Solution: dont response scroll direction change that less than ... seconds

Implements current verse bar using anchorat. The problems are:

1. Trigger skip when scrolling too fast
2. Flipping when scrolling up at the trigger area

Fail at populating the vector (always 0)

Genesis 2:24 for checking

```cpp
QRegularExpression(R"((__\d\.(?:\s*\d\.)?)(.*))"),
QRegularExpression(R"((__\([a-gw](?:\) \((?:a|ith))?\))(.*))"),
QRegularExpression(R"((__(?:I{1,3}|IV|VI?)\.)(.*))"),
QRegularExpression(R"((__\(i+\))(.*))"),
```