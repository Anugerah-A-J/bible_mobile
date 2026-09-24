import os
from pathlib import Path
import re
import sqlite3


def bsb():
    input_path = "bsb_tables.tsv"  # https://bereanbible.com/bsb_tables.tsv
    input_size = os.path.getsize(input_path)
    processed_size = 0

    print(f"Inputting {input_path}")

    book = ""
    chapter = ""
    verse = 0
    hdg = ""
    crossref = ""

    with open(input_path, encoding="utf-16-le") as input:
        i = 0
        for line in input:
            processed_size += len(line.encode("utf-16-le"))

            if i == 0:
                continue

            cols = line.split("\t")

            if cols[5] == "":
                i -= 1
                continue

            sort = i
            language = cols[4]

            if cols[12] != "":
                match = re.match(r"(.+?)\s+(\d+):(\d+)", cols[12])
                if not match:
                    raise ValueError(r"""re.match(r"(.+?)\s+(\d+):(\d+)", cols[12])""")
                book_chapter_verse = list(match.groups())
                book = book_chapter_verse[0]
                chapter = book_chapter_verse[1]
                verse = book_chapter_verse[2]

            if cols[13] != "":
                hdg = cols[13]
                crossrefs = re.findall(r">([^<]+)</a>", cols[14])
                crossref = " ,".join(crossrefs)

            if cols[4] == "Greek":
                strong = cols[11]
            else:
                strong = cols[10]

            if strong == "":
                strong = 0

            original = cols[5]
            translit = cols[7]
            parsing = cols[9]
            bsb = (
                cols[17].strip()
                + cols[18].strip()
                + cols[19].strip()
                + cols[20].strip()
            )
            footnotes = cols[21]

            cur.execute(f"""INSERT INTO bsb VALUES(
    {sort},
    '{language}',
    '{book}',
    {chapter},
    {verse},
    '{hdg}',
    '{crossref}',
    {strong},
    '{original}',
    '{translit}',
    '{parsing}',
    '{bsb}',
    '{footnotes}')""")
            print(f"Progress: {100 * processed_size / input_size}%\r", end="")
            i += 1
    print("Progress: 100%")
    print("Success!")
    con.commit()


def tbesh():
    input_path = (
        Path("STEPBible-Data-TyndaleData")
        / "TBESH - Translators Brief lexicon of Extended Strongs for Hebrew - STEPBible.org CC BY.txt"
    )  # https://github.com/STEPBible/STEPBible-Data/archive/refs/tags/TyndaleData.zip

    print(f"Inputting {input_path}")

    with open(input_path, encoding="utf-8-sig") as input:
        for line in input:
            if len(line) < 2 or line[0] != "H" or not line[1].isdigit():
                continue
            cols = line.split("\t")
            strong = int("".join(filter(str.isdigit, cols[0])))
            heb = cols[1]
            translit = cols[2]
            morph = cols[3].split(":")
            lang = (
                morph[0]
                .replace("A", "Aramaic")
                .replace("H", "Hebrew")
                .replace("G", "Greek")
                .replace("N", "Name")
            )

            type = gender = xtra = ""
            if len(morph) > 1:
                morph = morph[1].split("-")
                type = (
                    morph[0]
                    .replace("A", "Adjective")
                    .replace("Adv", "Adverb")
                    .replace("Art", "Article")
                    .replace("Cond", "Conditional")
                    .replace("Conj", "Conjunction")
                    .replace("Cor", "Correlative")
                    .replace("DemP", "Demonstrative Pn")
                    .replace("ImpP", "Impersonal Pn")
                    .replace("Intg", "Interogative")
                    .replace("Intj", "Interjection")
                    .replace("N", "Noun")
                    .replace("Neg", "Negative")
                    .replace("Part", "Particle")
                    .replace("Prep", "Preposition")
                    .replace("PerP", "Personal Pn")
                    .replace("PosP", "Possessive Pn")
                    .replace("RefP", "Reflexive Pn")
                    .replace("RelP", "Relative Pn")
                    .replace("V", "Verb")
                )
                if len(morph) > 1:
                    gender = (
                        morph[1]
                        .replace("F", "Female")
                        .replace("M", "Male")
                        .replace("N", "Neuter")
                        .replace("C", "Common")
                        .replace("P", " Plural")
                        .replace("S", " Singular")
                    )
                if len(morph) > 2:
                    xtra = (
                        morph[2]
                        .replace("L", "Location")
                        .replace("P", "Person")
                        .replace("LG", "Gentilic")
                        .replace("PG", "Gentilic")
                        .replace("T", "Title")
                    )
            gloss = cols[4]
            meaning = (
                cols[5]
                .replace(
                    "(CLBL)", "(J. Green's A Concise Lexicon of the Biblical Languages)"
                )
                .replace(
                    "(TWOT)",
                    "(Harris, Archer, & Waltke's Theological Wordbook of the Old Testament)",
                )
            )
            cur.execute(f"""INSERT INTO tbesh VALUES(
    {strong},
    '{heb}',
    '{translit}',
    '{lang}',
    '{type}',
    '{gender}',
    '{xtra}',
    '{gloss}',
    '{meaning}')""")
    print("Success!")
    con.commit()


def tbesg():
    input_path = (
        Path("STEPBible-Data-TyndaleData")
        / "TBESG - Translators Brief lexicon of Extended Strongs for Greek - STEPBible.org CC BY.txt"
    )  # https://github.com/STEPBible/STEPBible-Data/archive/refs/tags/TyndaleData.zip

    print(f"Inputting {input_path}")

    with open(input_path, encoding="utf-8-sig") as input:
        for line in input:
            if len(line) < 2 or line[0] != "G" or not line[1].isdigit():
                continue
            cols = line.split("\t")
            strong = int("".join(filter(str.isdigit, cols[0])))
            gloss = cols[1]
            greek = cols[2]
            translit = cols[3]
            morph = cols[4].split(":")
            lang = (
                morph[0]
                .replace("A", "Aramaic")
                .replace("H", "Hebrew")
                .replace("G", "Greek")
                .replace("N", "Name")
            )
            type = gender = xtra = ""
            if len(morph) > 1:
                morph = morph[1].split("-")
                type = (
                    morph[0]
                    .replace("A", "Adjective")
                    .replace("Adv", "Adverb")
                    .replace("Art", "Article")
                    .replace("Cond", "Conditional")
                    .replace("Conj", "Conjunction")
                    .replace("Cor", "Correlative")
                    .replace("DemP", "Demonstrative Pn")
                    .replace("ImpP", "Impersonal Pn")
                    .replace("Intg", "Interogative")
                    .replace("Intj", "Interjection")
                    .replace("N", "Noun")
                    .replace("Neg", "Negative")
                    .replace("Part", "Particle")
                    .replace("Prep", "Preposition")
                    .replace("PerP", "Personal Pn")
                    .replace("PosP", "Possessive Pn")
                    .replace("RefP", "Reflexive Pn")
                    .replace("RelP", "Relative Pn")
                    .replace("V", "Verb")
                )
                if len(morph) > 1:
                    gender = (
                        morph[1]
                        .replace("F", "Female")
                        .replace("M", "Male")
                        .replace("N", "Neuter")
                        .replace("C", "Common")
                    )
                if len(morph) > 2:
                    xtra = (
                        morph[2]
                        .replace("L", "Location")
                        .replace("P", "Person")
                        .replace("LG", "Gentilic")
                        .replace("PG", "Gentilic")
                        .replace("T", "Title")
                    )
            meaning = (
                cols[5]
                .replace("(AS)", "(Abbott Smith)")
                .replace("(ML)", "(Middle Liddell)")
                .replace("(MT)", "(Mounce's Teknia)")
            )
            cur.execute(f"""INSERT INTO tbesh VALUES(
    {strong},
    '{gloss}',
    '{greek}',
    '{translit}',
    '{lang}',
    '{type}',
    '{gender}',
    '{xtra}',
    '{meaning}')""")
    print("Success!")
    con.commit()


con = sqlite3.connect("db/bsb.db")
cur = con.cursor()

cur.execute("DROP TABLE IF EXISTS bsb")
cur.execute("DROP TABLE IF EXISTS tbesh")
cur.execute("DROP TABLE IF EXISTS tbesg")
cur.execute("""CREATE TABLE "bsb" (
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
)""")
cur.execute("""CREATE TABLE "tbesh" (
    "Strong" INTEGER,
    "Hebrew" TEXT NOT NULL,
    "Transliteration" TEXT NOT NULL,
    "Language" TEXT NOT NULL,
    "Type" TEXT,
    "Gender" TEXT,
    "Extra" TEXT,
    "Gloss" TEXT NOT NULL,
    "Meaning" TEXT NOT NULL
)""")
cur.execute("""CREATE TABLE "tbesg" (
    "Strong" INTEGER,
    "Gloss" TEXT NOT NULL,
    "Greek" TEXT NOT NULL,
    "Transliteration" TEXT NOT NULL,
    "Language" TEXT NOT NULL,
    "Type" TEXT,
    "Gender" TEXT,
    "Extra" TEXT,
    "Meaning" TEXT NOT NULL
)""")

bsb()
tbesh()
tbesg()

con.close()
