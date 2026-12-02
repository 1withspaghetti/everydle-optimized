import fs from "fs";
import { resolve } from "path";

function parseWords(file: string) {
    const data = fs.readFileSync(resolve(import.meta.dirname, file), { encoding: "utf-8" })
    return data
        .split("\n")
        .map(w => w.trim())
        .filter(w => w.length > 0);
}

const answers = parseWords("answers.txt");
const guesses = parseWords("guesses.txt");

export { answers, guesses };

function formatLetterSets(letterSets: Set<string>[]) {
    return letterSets.map((set, i) => `${i} (${set.size}): ${set.keys().toArray().sort().join(" ")}`).join('\n')
}

export { formatLetterSets };
