#include "util.h"

word_mask assemble_target_mask(char *target_file)
{
    FILE *fp = fopen(target_file, "r");
    if (fp == NULL)
    {
        printf("Unable to open %s\n", target_file);
        exit(1);
    }

    word_mask target = {0};

    char line[WL + 1 + 1]; // 5 chars + newline + null terminator (unless EOF)
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        for (int i = 0; i < WL; i++)
        {
            // Enables all bits that are required for each target word
            target.mask[i] |= 0b1 << (line[i] - 'A');
        }
    }

    fclose(fp);

    return target;
}

// Reads from the file and returns a pointer to a newly allocated array with all the masks
void assemble_candidate_masks(char *target_file, word_mask **candidates, word_frequencies *frequencies, int *len)
{
    struct stat st;
    if (stat(target_file, &st) != 0)
    {
        printf("Unable to stat %s\n", target_file);
        exit(1);
    }

    int estimate_num = (st.st_size + 1) / (WL + 1); // Add extra newline for EOF and then divide by word length plus newline

    *candidates = malloc(estimate_num * sizeof(word_mask));
    memset(frequencies, 0, sizeof(word_frequencies));

    FILE *fp = fopen(target_file, "r");
    if (fp == NULL)
    {
        printf("Unable to open %s\n", target_file);
        exit(1);
    }

    int num = 0;
    char line[WL + 1 + 1]; // 5 chars + newline + null terminator (unless EOF)
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        for (int i = 0; i < WL; i++)
        {
            int l = line[i] - 'A';
            // Assemble each mask with the bit of the letter it supplies
            (*candidates)[num]
                .mask[i] = 0b1 << l;
            // Update the frequency
            frequencies->freq[i][l]++;
        }
        num++;
    }

    fclose(fp);

    *len = num;
    if (num != estimate_num)
    {
        printf("Error: Detected %d words but only read %d\n", estimate_num, num);
        exit(1);
    }
}

void apply_mask(word_mask *target, word_mask *candidate)
{
    for (int i = 0; i < WL; i++)
    {
        target->mask[i] &= ~candidate->mask[i];
    }
}

// The number of remaining bits that have yet to be fulfilled (set to 0), lower is better
int score_mask(word_mask *target)
{
    int sum = 0;
    for (int i = 0; i < WL; i++)
    {
        sum += __builtin_popcount(target->mask[i]);
    }
    return sum;
}

void print_mask(word_mask *mask)
{
    for (int i = 0; i < WL; i++)
    {
        for (int b = 0; b < AL; b++)
        {
            printf(((mask->mask[i] >> (sizeof(u_int32_t) * 8 - 1 - b)) & 0b1) ? "1" : "0");
        }
        printf("\n");
    }
}

void print_mask_word(word_mask *mask)
{
    for (int i = 0; i < WL; i++)
    {
        printf("%c", 'A' + bit_index(mask->mask[i]));
    }
}

// Returns the index of the enabled bit, assuming there is exactly one bit enabled
int bit_index(u_int32_t letter_mask)
{
    for (int b = 0; b < sizeof(u_int32_t) * 8; b++)
    {
        if (letter_mask & 0b1)
        {
            return b;
        }
        letter_mask = letter_mask >> 1;
    }
    return 32;
}

void print_frequencies(word_frequencies *frequencies)
{
    // Table header
    printf("    |");
    for (int l = 0; l < AL; l++)
        printf(" %4c", 'A' + (char)l);
    printf("\n");
    // Splitter
    printf("----+");
    for (int l = 0; l < AL; l++)
        printf("-----");
    printf("\n");
    // Rows
    for (int i = 0; i < WL; i++)
    {
        printf("%3i |", i);
        for (int l = 0; l < AL; l++)
        {
            printf(" %4i", frequencies->freq[i][l]);
        }
        printf("\n");
    }
}

// Returns a score (lower is better) of the candidate based on the current target and frequencies.
int score_candidate(word_mask *candidate, word_mask *curr_target, word_frequencies *frequencies)
{
    int sum = 0;
    for (int i = 0; i < WL; i++)
    {
        if (curr_target->mask[i] & candidate->mask[i])
        {
            sum += frequencies->freq[i][bit_index(candidate->mask[i])];
        }
        else
        {
            sum += 2 << 16;

            // sum += __builtin_popcount(curr_target->mask[i]);

            // for (int l = 0; l < AL; l++)
            // {
            //     if (curr_target->mask[i] & (0b1 << l))
            //         sum += frequencies->freq[i][l];
            // }
        }
    }
    return sum;
}