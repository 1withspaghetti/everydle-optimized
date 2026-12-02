#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

#define WL 5

void getmask(u_int32_t *mask, char *word);
void applymask(u_int32_t *target, u_int32_t *candidate);
int score(u_int32_t *curr_target);
void printmask(u_int32_t *mask);
off_t fsize(const char *filename);

int main()
{

    // Assemble target mask

    FILE *target_fp = fopen("answers.txt", "r");
    if (target_fp == NULL)
    {
        printf("Unable to open answers.txt\n");
        return 1;
    }

    u_int32_t target_mask[WL] = {0};

    char target_line[WL + 1 + 1]; // 5 chars + newline + null terminator (unless EOF)
    while (fgets(target_line, sizeof(target_line), target_fp) != NULL)
    {
        for (int i = 0; i < WL; i++)
        {
            target_mask[i] |= 0b1 << (target_line[i] - 'A');
        }
    }

    fclose(target_fp);

    printf("Target Mask:\n");
    printmask(target_mask);
    printf("\n");

    // Assemble candidate mask array

    int candidate_len = (fsize("guesses.txt") + 1) / (WL + 1); // Add extra newline for EOF and then divide by word length plus newline

    char *candidates = malloc(candidate_len * WL);
    u_int32_t *candidate_masks = malloc(candidate_len * WL * sizeof(u_int32_t));

    FILE *candidate_fp = fopen("guesses.txt", "r");
    if (candidate_fp == NULL)
    {
        printf("Unable to open guesses.txt\n");
        return 1;
    }

    int candidate_i = 0;
    char candidate_line[WL + 1 + 1]; // 5 chars + newline + null terminator (unless EOF)
    while (fgets(candidate_line, sizeof(candidate_line), candidate_fp) != NULL)
    {
        memcpy(&candidates[candidate_i * 5], candidate_line, WL * sizeof(char));
        for (int i = 0; i < WL; i++)
        {
            candidate_masks[candidate_i * 5 + i] |= 0b1 << (candidate_line[i] - 'A');
        }
        candidate_i++;
    }

    fclose(candidate_fp);

    if (candidate_i != candidate_len)
    {
        printf("Error: Detected %d words but only read %d\n", candidate_len, candidate_i);
        return 1;
    }

    printf("Parsed %d candidates\n\n", candidate_len);

    u_int32_t curr_target_mask[WL];
    memcpy(curr_target_mask, target_mask, WL * sizeof(u_int32_t));

    // Testing with a few candidates to make sure masks are applied correctly
    // Full loop of all 41k values takes ~1ms
    for (int i = 0; i < candidate_len; i += 100)
    {
        printf("Applying mask of %.*s\n", WL, &candidates[i * WL]);
        printmask(&candidate_masks[i * WL]);

        applymask(curr_target_mask, &candidate_masks[i * WL]);

        printf("Resulting mask:\n");
        printmask(curr_target_mask);

        printf("Score: %d\n\n", score(curr_target_mask));
    }

    return 0;
}

// Expects mask to be an array of length 5
// Writes the mask representing word to the *mask
void getmask(u_int32_t *mask, char *word)
{
    for (int i = 0; i < WL; i++)
    {
        mask[i] = 0b1 << (word[i] - 'A');
    }
}

void applymask(u_int32_t *target, u_int32_t *candidate)
{
    for (int i = 0; i < WL; i++)
    {
        target[i] &= ~candidate[i];
    }
}

// The number of remaining bits that have yet to be fulfilled (set to 0), lower is better
int score(u_int32_t *curr_target)
{
    int sum = 0;
    for (int i = 0; i < WL; i++)
    {
        sum += __builtin_popcount(curr_target[i]);
    }
    return sum;
}

void printmask(u_int32_t *mask)
{
    for (int i = 0; i < WL; i++)
    {
        for (int b = 0; b < sizeof(u_int32_t) * 8; b++)
        {
            printf(((mask[i] >> (sizeof(u_int32_t) * 8 - 1 - b)) & 0b1) ? "1" : "0");
        }
        printf("\n");
    }
}

off_t fsize(const char *filename)
{
    struct stat st;

    if (stat(filename, &st) == 0)
        return st.st_size;

    return -1;
}