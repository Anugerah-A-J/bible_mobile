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
[x] prev and next button
[x] Hebrews 11
    D/default : "a: <a href=\"John/1/1–5\">John 1:1–5</a>"
    D/default : "a: <a href=\"Genesis 4–9\">Genesis 4–9</a>"
[x] update numpadwidget when stack overflows
[x] titlebar in bookwidget
[x] calibrate for edge to edge and make book widget text unselectable
[ ] versewidget show in all english and then translationwidget show the translation table
    [ ] erase
        [
        ]
         . . .
         vvv
          -
[ ] button to change book from versewidget

Implements current verse bar using anchorat. The problems are:
1. Trigger skip when scrolling too fast
2. Flipping when scrolling up at the trigger area

Fail at populating the vector (always 0)

```cpp
#include <QMainWindow>
#include <QWindow>
#include <QMargins>
#include <QWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        // Setup your UI elements and central widget here
    }

protected:
    void showEvent(QShowEvent *event) override {
        QMainWindow::showEvent(event);

        if (QWindow *win = windowHandle()) {
            // Apply initial safe area margins
            centralWidget()->setContentsMargins(win->safeAreaMargins());

            // Listen for changes (device rotation, virtual keyboard appearance, etc.)
            connect(win, &QWindow::safeAreaMarginsChanged, this, [this](const QMargins &margins) {
                centralWidget()->setContentsMargins(margins);
            });
        }
    }
};
```
Genesis 2:24 for checking