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
word_mask *assemble_candidate_masks(char *target_file, int *len)
{
    struct stat st;
    if (stat(target_file, &st) != 0)
    {
        printf("Unable to stat %s\n", target_file);
        exit(1);
    }

    int estimate_num = (st.st_size + 1) / (WL + 1); // Add extra newline for EOF and then divide by word length plus newline

    word_mask *candidates = malloc(estimate_num * sizeof(word_mask));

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
            // Assemble each mask with the bit of the letter it supplies
            candidates[num].mask[i] = 0b1 << (line[i] - 'A');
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

    return candidates;
}

void apply_mask(word_mask *target, word_mask *candidate)
{
    for (int i = 0; i < WL; i++)
    {
        target->mask[i] &= ~candidate->mask[i];
    }
}

// The number of remaining bits that have yet to be fulfilled (set to 0), lower is better
int score(word_mask *target)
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
        for (int b = 0; b < sizeof(u_int32_t) * 8; b++)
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
        for (int b = 0; b < sizeof(u_int32_t) * 8; b++)
        {
            if ((mask->mask[i] >> b) & 0b1)
            {
                printf("%c", 'A' + (char)b);
                break;
            }
        }
    }
}