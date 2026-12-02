import { answers, guesses, formatLetterSets } from "./util.ts";

const WORD_LENGTH = 5;
const LETTERS = "ABCDEFGHIGKLMNOPQRSTUVWXYZ";
const LETTERS_SET = new Set(LETTERS.split(""));

// Assemble all the requirements into a set for each letter
// [new Set(), new Set(), new Set(), new Set(), new Set()]
const neededLetters: Set<string>[] = new Array(WORD_LENGTH).fill(0).map(() => new Set());

// For each answer
for (const answer of answers) {
    // For each letter
    for (let i = 0; i < WORD_LENGTH; i++) {
        // Add that letter to the overall letter set if it doesn't exist
        neededLetters[i]!.add(answer.charAt(i));
    }
}

const notNeededLetters = neededLetters.map(set => LETTERS_SET.difference(set));

console.log("Needed letters:")
console.log(formatLetterSets(neededLetters)+"\n");
console.log("Not-needed letters:")
console.log(formatLetterSets(notNeededLetters)+"\n");


// Find a list of words in "guesses" that overall cover every letter (at the correct index) needed to solve every answer


