using System.Text;
using System.Text.RegularExpressions;

var input = "bsb_tables.tsv";//https://bereanbible.com/bsb_tables.tsv
var output = "bsb.tsv";

Console.WriteLine($"Creating {output}");

var file_size = new FileInfo(input).Length;
using StreamReader reader = new(input, Encoding.Unicode);
using StreamWriter writer = new(output);

string[] header = {
    "Sort",
    "Language",
    "Book",
    "Chapter",
    "Verse",
    "Hdg",
    "Crossref",
    "Str",
    "Original",
    "Translit",
    "Parsing",
    "BSB",
    "footnotes"};
int last_space_index;
string[] chapter_verse;
string book = "";
string chapter = "";
string verse = "";

string hdg = "";
string crossref = "";

string? line;
string[] cols;
for (int i = 0; (line = reader.ReadLine()) != null; i++)
{
    if (i == 0)
    {
        writer.WriteLine(string.Join("\t", header));
        continue;
    }

    cols = line.Split('\t');

    if (cols[5] == "")
    {
        i--;
        continue;
    }

    writer.Write($"{i}\t{cols[4]}\t");//Sort & Language

    if (cols[12] != "")
    {
        last_space_index = cols[12].LastIndexOf(' ');
        chapter_verse = cols[12].Substring(last_space_index + 1).Split(':');

        book = cols[12].Substring(0, last_space_index);
        chapter = chapter_verse[0];
        verse = chapter_verse[1];
    }
    writer.Write($"{book}\t{chapter}\t{verse}\t");

    if (cols[13] != "")
    {
        hdg = cols[13];
        MatchCollection matches = Regex.Matches(cols[14], ">([^<]+)</a>");
        crossref = string.Join(", ", matches.Cast<Match>().Select(m => m.Groups[1].Value));
    }
    writer.Write($"{hdg}\t{crossref}\t");

    if (cols[4] == "Hebrew")
    {
        writer.Write($"{cols[10]}\t");//Str
    }
    else
    {
        writer.Write($"{cols[11]}\t");//Str
    }
    writer.Write($"{cols[5]}\t");//Original
    writer.Write($"{cols[7]}\t{cols[9]}\t");//Translit & Parsing

    writer.Write($"{cols[17].Trim() +
                    cols[18].Trim() +
                    cols[19].Trim() +
                    cols[20].Trim()}\t");//BSB

    writer.WriteLine($"{cols[21]}");//footnotes
    Console.Write($"Progress: {100 * reader.BaseStream.Position / file_size}%\r");
}
Console.WriteLine("Progress: 100%");
Console.WriteLine("Success!");
