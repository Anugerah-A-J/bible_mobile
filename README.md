set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
QSQLITE

```
.open db/bsb.db
.read schema.sql
.import --csv --skip 1 bsb.tsv bsb --colsep "\t"
```


```dart
import 'dart:io';

import 'package:flutter/services.dart';
import 'package:sqflite_common/sqflite.dart';
import 'package:path/path.dart';

class Bsb {
  static String path = "";

  static Database? _db;

  static void init() async {
    var databasesPath = await getDatabasesPath();
    var path = join(databasesPath, "bsb.db");

    var exists = await databaseExists(path);

    if (!exists) {
      // Should happen only the first time you launch your application
      print("Creating new copy from asset");

      // Make sure the parent directory exists
      try {
        await Directory(dirname(path)).create(recursive: true);
      } catch (_) {}

      // Copy from asset
      ByteData data = await rootBundle.load(url.join("assets", "bsb.db"));
      List<int> bytes = data.buffer.asUint8List(
        data.offsetInBytes,
        data.lengthInBytes,
      );

      // Write and flush the bytes written
      await File(path).writeAsBytes(bytes, flush: true);
    } else {
      print("Opening existing database");
    }

    _db = await openDatabase(path, readOnly: true);
  }

  static Future<List<Map>> ot() async {
    return await _db!.rawQuery(
      "SELECT DISTINCT \"Book\" FROM \"bsb\" WHERE \"Language\" = 'Hebrew';",
    );
  }

  static Future<List<Map>> nt() async {
    return await _db!.rawQuery(
      "SELECT DISTINCT \"Book\" FROM \"bsb\" WHERE \"Language\" = 'Greek';",
    );
  }

  static Future<List<Map>> max_chapter(String book) async {
    return await _db!.rawQuery(
      "SELECT MAX(\"Chapter\") FROM \"bsb\" WHERE \"Book\" = '$book';",
    );
  }

  static Future<List<Map>> max_verse(String book, String chapter) async {
    return await _db!.rawQuery(
      "SELECT MAX(\"Verse\") FROM \"bsb\" WHERE \"Book\" = '$book' AND \"Chapter\" = '$chapter';",
    );
  }

  static Future<List<Map>> verses(String book, String chapter) async {
    return await _db!.rawQuery(
      "SELECT \"Book\", \"Chapter\", \"Verse\", \"Hdg\", \"Crossref\", \"Original\", \"Translit\", \"Parsing\", \"BSB\", \"footnotes\" FROM \"bsb\" WHERE \"Book\" = '$book' AND \"Chapter\" = '$chapter';",
    );
  }
}

```