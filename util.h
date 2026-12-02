#ifndef UTIL_H
#define UTIL_H

#define WL 5

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

typedef struct word_mask
{
    u_int32_t mask[WL];
} word_mask;

word_mask assemble_target_mask(char *targetFile);
word_mask *assemble_candidate_masks(char *candidateFile, int *num);

void apply_mask(word_mask *target, word_mask *candidate);
int score(word_mask *target);
void print_mask(word_mask *mask);
void print_mask_word(word_mask *mask);

#endif