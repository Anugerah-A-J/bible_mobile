using System.Text;
using System.Text.RegularExpressions;

var bsb_tables = "bsb_tables.tsv";
var bsb = "bsb.tsv";

using StreamReader reader = new(bsb_tables, Encoding.Unicode);
var reader_separator = '\t';
using StreamWriter writer = new(bsb);
var writer_separator = '\t';

var line = reader.ReadLine();
var line_array = line.Split(reader_separator);

int last_space_index;
string[] chapter_verse;
string book = "";
string chapter = "";
string verse = "";

string hdg = "";
string crossref = "";

for (int i = 0; line != null; i++, line = reader.ReadLine(), line_array = line.Split(reader_separator))
{
    if (i == 0)
    {
        writer.WriteLine($"Sort{reader_separator}Language{reader_separator}Book{reader_separator}Chapter{reader_separator}Verse{reader_separator}Hdg{reader_separator}Crossref{reader_separator}Original{reader_separator}Translit{reader_separator}Parsing{reader_separator}BSB{reader_separator}footnotes");
        continue;
    }

    if (line_array[5] == "")
    {
        i--;
        continue;
    }

    writer.Write($"{i}{reader_separator}{line_array[4]}{reader_separator}");//Sort & Language

    if (line_array[12] != "")
    {
        last_space_index = line_array[12].LastIndexOf(' ');
        chapter_verse = line_array[12].Substring(last_space_index + 1).Split(':');

        book = line_array[12].Substring(0, last_space_index);
        chapter = chapter_verse[0];
        verse = chapter_verse[1];
    }
    writer.Write($"{book}{reader_separator}{chapter}{reader_separator}{verse}{reader_separator}");

    if (line_array[13] != "")
    {
        hdg = line_array[13];
        // if (line_array[14] != "")
        // {
        // }
        // else
        // {
        // }
        MatchCollection matches = Regex.Matches(line_array[14], ">([^<]+)</a>");
        crossref = string.Join(", ", matches.Cast<Match>().Select(m => m.Groups[1].Value));
    }
    writer.Write($"{hdg}{reader_separator}{crossref}{reader_separator}");

    // if (line_array[4] == "Hebrew")
    // {
    //     for (int j = line_array[5].Length - 1; j >= 0; j--)
    //     {
    //         writer.Write(line_array[5][j]);
    //     }
    //     writer.Write(reader_separator);
    // }
    // else
    // {
    //     writer.Write($"{line_array[5]}{reader_separator}");
    // }
    writer.Write($"{line_array[5]}{reader_separator}");
    writer.Write($"{line_array[7]}{reader_separator}{line_array[9]}{reader_separator}");//Translit & Parsing

    writer.Write($"{line_array[17] +
                    line_array[18] +
                    line_array[19] +
                    line_array[20]}{reader_separator}");//BSB

    writer.WriteLine($"{line_array[21]}");//footnotes
    Console.Write($"Write line {line_array[2]} of {754647}: {100 * int.Parse(line_array[2]) / 754647}%\r");
}
Console.WriteLine();