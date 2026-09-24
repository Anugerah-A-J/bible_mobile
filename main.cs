#:package Microsoft.Data.Sqlite@10.0.12
using Microsoft.Data.Sqlite;
using System.Text;
using System.Text.RegularExpressions;

class Program
{
    static void Main(string[] args)
    {
        using var connection = new SqliteConnection("Data Source=db/bsb.db");
        connection.Open();

        using var command = connection.CreateCommand();
        // command.CommandText = """
        //     SELECT name
        //     FROM user
        //     WHERE id = $id
        // """;
        // command.Parameters.AddWithValue("$id", id);
        command.CommandText = """
            DROP TABLE IF EXISTS bsb;
            DROP TABLE IF EXISTS tbesh;
            DROP TABLE IF EXISTS tbesg;
            """;
        command.ExecuteNonQuery();

        bsb();
        tbesh();
        tbesg();
    }

    static void bsb()
    {
        var input = "bsb_tables.tsv";//https://bereanbible.com/bsb_tables.tsv
        // var output = "bsb.tsv";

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
    }

    static void tbesh()
    {
        var input = Path.Combine(
            "STEPBible-Data-TyndaleData",
            "TBESH - Translators Brief lexicon of Extended Strongs for Hebrew - STEPBible.org CC BY.txt"
        );//https://github.com/STEPBible/STEPBible-Data/archive/refs/tags/TyndaleData.zip
        var output = "tbesh.tsv";

        Console.WriteLine($"Creating {output}");

        var file_size = new FileInfo(input).Length;
        using StreamReader reader = new(input);
        using StreamWriter writer = new(output);
        string[] header = {
            "Strong",
            "Hebrew",
            "Transliteration",
            "Language",
            "Type",
            "Gender",
            "Extra",
            "Gloss",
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
                line[0] != 'H' ||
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

            morph = cols[3].Split(':');
            writer.Write($"{morph[0]
                .Replace("A", "Aramaic")
                .Replace("H", "Hebrew")
                .Replace("G", "Greek")
                .Replace("N", "Name")}\t");

            if (morph.Length > 1)
            {
                morph = morph[1].Split("-");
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
                        .Replace("C", "Common")
                        .Replace("P", " Plural")
                        .Replace("S", " Singular"));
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

            writer.Write($"{cols[4]}\t");

            writer.WriteLine(cols[5]
                .Replace("(CLBL)",
                    "(J. Green's A Concise Lexicon of the Biblical Languages)")
                .Replace("(TWOT)",
                    "(Harris, Archer, & Waltke's Theological Wordbook of the Old Testament)"));

            Console.Write($"Progress: {100 * reader.BaseStream.Position / file_size}%\r");
        }

        Console.WriteLine("Progress: 100%");
        Console.WriteLine("Success!");
    }

    static void tbesg()
    {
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
    }
}
