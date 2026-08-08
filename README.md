set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
QSQLITE

```
.open db/bsb.db
.read schema.sql
.import --csv --skip 1 bsb.tsv bsb --colsep "\t"
```

weird bug: pressing back key at book widget triggers exit. This only happens when book widget is shown for the first time since the app is started