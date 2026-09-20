CREATE TABLE "bsb" (
    "Sort" INTEGER,
    "Language" TEXT NOT NULL,
    "Book" TEXT NOT NULL,
    "Chapter" INTEGER,
    "Verse" INTEGER,
    "Hdg" TEXT NOT NULL,
    "Crossref" TEXT,
    "Str" INTEGER,
    "Original" TEXT NOT NULL,
    "Translit" TEXT NOT NULL,
    "Parsing" TEXT NOT NULL,
    "BSB" TEXT NOT NULL,
    "footnotes" TEXT,
    PRIMARY KEY("Sort")
);

CREATE TABLE "tbesh" (
    "Strong" INTEGER,
    "Hebrew" TEXT NOT NULL,
    "Transliteration" TEXT NOT NULL,
    "Language" TEXT NOT NULL,
    "Type" TEXT,
    "Gender" TEXT,
    "Extra" TEXT,
    "Gloss" TEXT NOT NULL,
    "Meaning" TEXT NOT NULL
);

CREATE TABLE "tbesg" (
    "Strong" INTEGER,
    "Gloss" TEXT NOT NULL,
    "Greek" TEXT NOT NULL,
    "Transliteration" TEXT NOT NULL,
    "Language" TEXT NOT NULL,
    "Type" TEXT,
    "Gender" TEXT,
    "Extra" TEXT,
    "Meaning" TEXT NOT NULL
);