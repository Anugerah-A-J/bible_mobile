void main() {
    IO.println("Creating tbesg.tsv");

    var input = Path.of(
            "STEPBible-Data-TyndaleData\\TBESG - Translators Brief lexicon of Extended Strongs for Greek - STEPBible.org CC BY.txt");

    var output = Path.of("tbesg.tsv");

    try (var reader = Files.newBufferedReader(input);
            var writer = Files.newBufferedWriter(output)) {
        var input_size = Files.size(input);
        var output_size = 0;

        var header = "Strong\tGloss\tGreek\tTransliteration\tLanguage\tType\tGender\tExtra\tMeaning";
        writer.write(header);
        writer.newLine();

        var line = reader.readLine();
        String[] cols;
        String[] morph;
        while (line != null) {
            output_size += line.getBytes().length;

            if (line.length() > 1
                    && line.charAt(0) == 'G'
                    && Character.isDigit(line.charAt(1))) {
                cols = line.split("\t");

                writer.write(
                        String.valueOf(
                                Integer.parseInt(
                                        cols[0].replace("G", ""))));
                writer.write('\t');

                writer.write(cols[1]);
                writer.write('\t');

                writer.write(cols[2]);
                writer.write('\t');

                writer.write(cols[3]);
                writer.write('\t');

                morph = cols[4].split(":");
                writer.write(morph[0]
                        .replace("A", "Aramaic")
                        .replace("H", "Hebrew")
                        .replace("G", "Greek")
                        .replace("N", "Name"));
                writer.write('\t');

                if (morph.length > 1) {
                    morph = morph[1].split("-");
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

                    if (morph.length > 1) {
                        writer.write(morph[1]
                                .replace("F", "Female")
                                .replace("M", "Male")
                                .replace("N", "Neuter")
                                .replace("C", "Common"));
                    }
                    writer.write('\t');

                    if (morph.length > 2) {
                        writer.write(morph[2]
                                .replace("L", "Location")
                                .replace("P", "Person")
                                .replace("LG", "Gentilic")
                                .replace("PG", "Gentilic")
                                .replace("T", "Title"));
                    }
                    writer.write('\t');
                } else {
                    writer.write("\t\t\t");
                }

                writer.write(cols[5]
                        .replace("(AS)", "(Abbott Smith)")
                        .replace("(ML)", "(Middle Liddell)")
                        .replace("(MT)", "(Mounce's Teknia)"));
                writer.newLine();

                IO.print("Progress: " + (output_size * 100 / input_size) + "%\r");
            }

            line = reader.readLine();
        }

        IO.println("Progress: 100%");
        IO.println("Success!");

    } catch (IOException e) {
        // TODO Auto-generated catch block
        e.printStackTrace();
    }
}