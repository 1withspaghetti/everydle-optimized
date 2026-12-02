#ifndef UTIL_H
#define UTIL_H

// Word length, e.g. SOARE
#define WL 5
// Alphabet length
#define AL 26

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

typedef struct word_mask
{
    u_int32_t mask[WL];
} word_mask;

typedef struct word_frequencies
{
    u_int32_t freq[WL][AL];
} word_frequencies;

word_mask assemble_target_mask(char *targetFile);
void assemble_candidate_masks(char *target_file, word_mask **candidates, word_frequencies *frequencies, int *len);

void apply_mask(word_mask *target, word_mask *candidate);
int score_mask(word_mask *target);
void print_mask(word_mask *mask);
void print_mask_word(word_mask *mask);
int bit_index(u_int32_t letter_mask);
void print_frequencies(word_frequencies *frequencies);
int score_candidate(word_mask *candidate, word_mask *curr_target, word_frequencies *frequencies);

#endif