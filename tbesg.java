import java.io.IOException;

void main() {

    var input = Path.of(
            "STEPBible-Data-TyndaleData/TBESG - Translators Brief lexicon of Extended Strongs for Greek - STEPBible.org CC BY.txt");

    var output = Path.of("tbesg.tsv");

    try (BufferedReader reader = Files.newBufferedReader(input);
            Stream<String> lines = reader.lines();
            BufferedWriter writer = Files.newBufferedWriter(output)) {

        var line_count = lines.count();

        var header = "Strong\tGloss\tGreek\tTransliteration\tLanguage\tType\tGender\tExtra\tMeaning\n";
        writer.write(header);

        var i = 0;
        var line = reader.readLine();
        var cols = line.split("\t");
        String[] morph;
        while (line != null) {

            if (line.charAt(0) == 'G' && Character.isDigit(line.charAt(1))) {

                cols = line.split("\t");

                writer.write(Integer.parseInt(cols[0].replace("G", "")));
                writer.write('\t');

                writer.write(Integer.parseInt(cols[1]));
                writer.write('\t');

                writer.write(Integer.parseInt(cols[2]));
                writer.write('\t');

                writer.write(Integer.parseInt(cols[3]));
                writer.write('\t');

                morph = cols[4].split(":");
                writer.write(morph[0]
                        .replace("A", "Aramaic")
                        .replace("H", "Hebrew")
                        .replace("G", "Greek")
                        .replace("N", "Name"));
                writer.write('\t');

                morph = morph[1].split("-");
                /*
                 * .replace("A","Adjective")
                 * .replace("Adv","Adverb")
                 * .replace("Art","Article")
                 * .replace("Cond","Conditional")
                 * .replace("Conj","Conjunction")
                 * .replace("Cor","Correlative")
                 * .replace("DemP","Demonstrative Pn")
                 * .replace("ImpP","Impersonal Pn")
                 * .replace("Intg","Interogative")
                 * .replace("Intj","Interjection")
                 * .replace("N","Noun")
                 * .replace("Neg","Negative")
                 * .replace("Part","Particle")
                 * .replace("Prep","Preposition")
                 * .replace("PerP","Personal Pn")
                 * .replace("PosP","Possessive Pn")
                 * .replace("RefP","Reflexive Pn")
                 * .replace("RelP","Relative Pn")
                 * .replace("V","Verb")
                 */
                writer.write(morph[0]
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
                        .replace("V", "Verb"));
                writer.write('\t');

                writer.write(morph[1]
                        .replace("F", "Female")
                        .replace("M", "Male")
                        .replace("N", "Neuter")
                        .replace("C", "Common"));
                writer.write('\t');

                writer.write(morph[2]
                        .replace("L", "Location")
                        .replace("P", "Person")
                        .replace("LG", "Gentilic")
                        .replace("PG", "Gentilic")
                        .replace("T", "Title"));
                writer.write('\t');

                writer.write(cols[5]
                        .replace("(AS)", "(Abbott Smith)")
                        .replace("(ML)", "(Middle Liddell)")
                        .replace("(MT)", "(Mounce's Teknia)"));
                writer.write('\n');

                IO.println("Progress: %i%\r".formatted(i * 100 / line_count));
            }

            i++;
            line = reader.readLine();
        }

    } catch (IOException e) {
        // TODO Auto-generated catch block
        e.printStackTrace();
    }
    IO.println("\nSuccess!");
}