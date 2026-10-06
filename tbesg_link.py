from pathlib import Path
import re
import sys

books = {
    "Gen": "Genesis",
    "Exo": "Exodus",
    "Lev": "Leviticus",
    "Num": "Numbers",
    "Deu": "Deuteronomy",
    "Jos": "Joshua",
    "Jdg": "Judges",
    "Rut": "Ruth",
    "1Sa": "1 Samuel",
    "2Sa": "2 Samuel",
    "1Ki": "1 Kings",
    "2Ki": "2 Kings",
    "1Ch": "1 Chronicles",
    "2Ch": "2 Chronicles",
    "Ezr": "Ezra",
    "Neh": "Nehemiah",
    "Est": "Esther",
    "Job": "Job",
    "Psa": "Psalm",
    "Pro": "Proverbs",
    "Ecc": "Ecclesiastes",
    "Sng": "Song of Solomon",
    "Isa": "Isaiah",
    "Jer": "Jeremiah",
    "Lam": "Lamentations",
    "Ezk": "Ezekiel",
    "Dan": "Daniel",
    "Hos": "Hosea",
    "Jol": "Joel",
    "Amo": "Amos",
    "Oba": "Obadiah",
    "Jon": "Jonah",
    "Mic": "Micah",
    "Nam": "Nahum",
    "Hab": "Habakkuk",
    "Zep": "Zephaniah",
    "Hag": "Haggai",
    "Zec": "Zechariah",
    "Mal": "Malachi",
    "Mat": "Matthew",
    "Mrk": "Mark",
    "Luk": "Luke",
    "Jhn": "John",
    "Act": "Acts",
    "Rom": "Romans",
    "1Co": "1 Corinthians",
    "2Co": "2 Corinthians",
    "Gal": "Galatians",
    "Eph": "Ephesians",
    "Php": "Philippians",
    "Col": "Colossians",
    "1Th": "1 Thessalonians",
    "2Th": "2 Thessalonians",
    "1Ti": "1 Timothy",
    "2Ti": "2 Timothy",
    "Tit": "Titus",
    "Phm": "Philemon",
    "Heb": "Hebrews",
    "Jas": "James",
    "1Pe": "1 Peter",
    "2Pe": "2 Peter",
    "1Jn": "1 John",
    "2Jn": "2 John",
    "3Jn": "3 John",
    "Jud": "Jude",
    "Rev": "Revelation",
}
books["Jude"] = "Jude"
books["1Pet"] = "1 Peter"
books["Matt"] = "Matthew"
books["1Cor"] = "1 Corinthians"
books["Luke"] = "Luke"
books["1Tim"] = "1 Timothy"
books["Acts"] = "Acts"

book_pattern = "(?:" + "|".join(books.keys()) + ")"

input_path = (
    Path("STEPBible-Data-TyndaleData")
    / "TBESG - Translators Brief lexicon of Extended Strongs for Greek - STEPBible.org CC BY.txt"
)  # https://github.com/STEPBible/STEPBible-Data/archive/refs/tags/TyndaleData.zip

line_num = 1
separator_pattern = r"([, ]|(?<=[^b]);|(?<=\d)b|(?<=ff)\.)"
chapter_verse_pattern = r"\d+((\.|:)\d+(ff)?(-\d+(:\d+)?)?|-\d+)?"
href_pattern = rf"{book_pattern}\.{chapter_verse_pattern}({separator_pattern}+{chapter_verse_pattern})*[.;:]*"

with open(input_path, encoding="utf-8-sig") as input:
    for line in input:
        links = re.findall(rf"<ref='{book_pattern}[^']+'>[^<]+</ref>", line)
        # link_count += len(links)
        for link in links:
            match = re.match(
                rf"<ref='({href_pattern})'>({href_pattern})</ref>",
                link,
            )
            if match:
                """
                <ref='Exo.4.14'>Exo.4:14</ref>
                <ref='Heb.5.4; 7.11; 9.4'>Heb.5:4, 7:11, 9:4</ref>
                <ref='Rev.9.11.'>Rev.9:11.</ref>
                <ref='Heb.11.4; 12.24'>Heb.11:4, 12:24</ref>
                <ref='1Ch.24.3, 10'>1Ch.24:3, 10</ref>
                <ref='Rev.9.1, 2, 11; 11.7; 17.8; 20.1, 3'>Rev.9:1, 2, 11, 11:7, 17:8, 20:1, 3</ref>
                <ref='Gal.4.24,25'>Gal.4:24,25</ref>
                <ref='Gen.4.2-10'>Gen.4:2-10</ref>
                <ref='Rev.1.20-2:1'>Rev.1:20-2:1</ref>
                <ref='Psa.150.1-6;'>Psa.150:1-6;</ref>
                <ref='Jhn.9:1ff; 10.21, 11:37ff'>Jhn.9:1ff; 10.21, 11:37</ref>
                <ref='Jude.24'>Ju 24</ref>
                <ref='1Pet.4.8'>1Pe.4:8</ref>
                <ref='Matt.3.13'>Mat.3:13</ref>
                <ref='1Cor.1.13'>1Co.1:13,</ref>
                <ref='Jhn.4.32; 6.27b, 55'>Jhn.4:32 6:27b, 55</ref>
                <ref='Act.9.2ff. 22:5ff.26.12,20'>Act.9.2ff. 22:5ff.26.12,20</ref>
                <ref='Rom.9.5:'>Rom.9:5:</ref>
                <ref='Luke.1.5'>Luk.1:5</ref>
                <ref='1Tim.6.10'>6:10</ref>
                <ref='Acts.27.12'>Act.27:12</ref>
                <ref='3Jn.11'>III Jo 11</ref>
                """
                continue
            else:
                print(f"An unmatched link is found at line {line_num}: {link}")
                # if match.group(1):
                #     print(re.split(separator_pattern, match.group(1)))
                # if match.group(2):
                #     print(re.split(separator_pattern, match.group(2)))
                sys.exit()
        line_num += 1

print("All links are matched")
