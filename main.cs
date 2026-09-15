using System.Text;
using System.Text.RegularExpressions;

var bsb_tables = "bsb_tables.tsv"; // get from https://bereanbible.com/bsb_tables.tsv
var bsb = "bsb.tsv";

var file_size = new FileInfo(bsb_tables).Length;
using StreamReader reader = new(bsb_tables, Encoding.Unicode);
var separator = '\t';
using StreamWriter writer = new(bsb);

int last_space_index;
string[] chapter_verse;
string book = "";
string chapter = "";
string verse = "";

string hdg = "";
string crossref = "";

string? row;
string[] cols;
for (int i = 0; (row = reader.ReadLine()) != null; i++)
{
    if (i == 0)
    {
        writer.WriteLine($"Sort{separator}Language{separator}Book{separator}Chapter{separator}Verse{separator}Hdg{separator}Crossref{separator}Str{separator}Original{separator}Translit{separator}Parsing{separator}BSB{separator}footnotes");
        continue;
    }

    cols = row.Split(separator);

    if (cols[5] == "")
    {
        i--;
        continue;
    }

    writer.Write($"{i}{separator}{cols[4]}{separator}");//Sort & Language

    if (cols[12] != "")
    {
        last_space_index = cols[12].LastIndexOf(' ');
        chapter_verse = cols[12].Substring(last_space_index + 1).Split(':');

        book = cols[12].Substring(0, last_space_index);
        chapter = chapter_verse[0];
        verse = chapter_verse[1];
    }
    writer.Write($"{book}{separator}{chapter}{separator}{verse}{separator}");

    if (cols[13] != "")
    {
        hdg = cols[13];
        MatchCollection matches = Regex.Matches(cols[14], ">([^<]+)</a>");
        crossref = string.Join(", ", matches.Cast<Match>().Select(m => m.Groups[1].Value));
    }
    writer.Write($"{hdg}{separator}{crossref}{separator}");

    if (cols[4] == "Hebrew")
    {
        writer.Write($"{cols[10]}{separator}");//Str
    }
    else
    {
        writer.Write($"{cols[11]}{separator}");//Str
    }
    writer.Write($"{cols[5]}{separator}");//Original
    writer.Write($"{cols[7]}{separator}{cols[9]}{separator}");//Translit & Parsing

    writer.Write($"{cols[17].Trim() +
                    cols[18].Trim() +
                    cols[19].Trim() +
                    cols[20].Trim()}{separator}");//BSB

    writer.WriteLine($"{cols[21]}");//footnotes
    Console.Write($"Progress: {100 * reader.BaseStream.Position / file_size}%\r");
}
Console.WriteLine("Progress: 100%");
Console.WriteLine("Success!");