var input = Path.Combine(
    "STEPBible-Data-TyndaleData",
    "TBESG - Translators Brief lexicon of Extended Strongs for Greek - STEPBible.org CC BY.txt"
);//https://github.com/STEPBible/STEPBible-Data/archive/refs/tags/TyndaleData.zip
var output = "tbesg.tsv";

Console.WriteLine($"Creating {output}");

var file_size = new FileInfo(input).Length;
using StreamReader reader = new(input);
using StreamWriter writer = new(output);
string[] header = {
    "Strong",
    "Gloss",
    "Greek",
    "Transliteration",
    "Language",
    "Type",
    "Gender",
    "Extra",
    "Meaning"};

string? line;
string[] cols;
string[] morph;
for (int i = 0; (line = reader.ReadLine()) != null; i++)
{
    if (i == 0)
    {
        writer.WriteLine(string.Join("\t", header));
        continue;
    }
    if (line.Length < 2 ||
        line[0] != 'G' ||
        !char.IsDigit(line[1]))
    {
        continue;
    }

    cols = line.Split('\t');

    writer.Write($"{int.Parse(
        cols[0]
            .Where(char.IsDigit)
            .ToArray())}\t");
    writer.Write($"{cols[1]}\t");
    writer.Write($"{cols[2]}\t");
    writer.Write($"{cols[3]}\t");

    morph = cols[4].Split(':');
    writer.Write($"{morph[0]
        .Replace("A", "Aramaic")
        .Replace("H", "Hebrew")
        .Replace("G", "Greek")
        .Replace("N", "Name")}\t");

    if (morph.Length > 1)
    {
        morph = morph[1].Split('-');
        writer.Write($"{morph[0]
            .Replace("A", "Adjective")
            .Replace("Adv", "Adverb")
            .Replace("Art", "Article")
            .Replace("Cond", "Conditional")
            .Replace("Conj", "Conjunction")
            .Replace("Cor", "Correlative")
            .Replace("DemP", "Demonstrative Pn")
            .Replace("ImpP", "Impersonal Pn")
            .Replace("Intg", "Interogative")
            .Replace("Intj", "Interjection")
            .Replace("N", "Noun")
            .Replace("Neg", "Negative")
            .Replace("Part", "Particle")
            .Replace("Prep", "Preposition")
            .Replace("PerP", "Personal Pn")
            .Replace("PosP", "Possessive Pn")
            .Replace("RefP", "Reflexive Pn")
            .Replace("RelP", "Relative Pn")
            .Replace("V", "Verb")}\t");

        if (morph.Length > 1)
        {
            writer.Write(morph[1]
                .Replace("F", "Female")
                .Replace("M", "Male")
                .Replace("N", "Neuter")
                .Replace("C", "Common"));
        }
        writer.Write('\t');

        if (morph.Length > 2)
        {
            writer.Write(morph[2]
                .Replace("L", "Location")
                .Replace("P", "Person")
                .Replace("LG", "Gentilic")
                .Replace("PG", "Gentilic")
                .Replace("T", "Title"));
        }
        writer.Write('\t');
    }
    else
    {
        writer.Write("\t\t\t");
    }

    writer.WriteLine(cols[5]
        .Replace("(AS)", "(Abbott Smith)")
        .Replace("(ML)", "(Middle Liddell)")
        .Replace("(MT)", "(Mounce's Teknia)"));

    Console.Write($"Progress: {100 * reader.BaseStream.Position / file_size}%\r");
}

Console.WriteLine("Progress: 100%");
Console.WriteLine("Success!");
