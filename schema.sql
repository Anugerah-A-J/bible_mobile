CREATE TABLE "bsb" (
    "Sort" INTEGER,
    "Language" TEXT NOT NULL,
    "Book" TEXT NOT NULL,
    "Chapter" INTEGER,
    "Verse" INTEGER,
    "Hdg" TEXT NOT NULL,
    "Crossref" TEXT,
    "Original" TEXT NOT NULL,
    "Translit" TEXT NOT NULL,
    "Parsing" TEXT NOT NULL,
    "BSB" TEXT NOT NULL,
    "footnotes" TEXT,
    PRIMARY KEY("Sort")
);