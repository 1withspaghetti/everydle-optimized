#include <stdlib.h>
#include <sys/types.h>
#include "util.h"

#define MAX_GUESSES 50

int main()
{

    // Assemble target mask

    word_mask target_mask = assemble_target_mask("answers.txt");

    // Assemble candidate mask array

    int candidate_len = 0;
    word_mask *candidates;
    word_frequencies frequencies;
    assemble_candidate_masks("guesses.txt", &candidates, &frequencies, &candidate_len);

    printf("Parsed %d candidates\n\n", candidate_len);
    printf("Frequencies:\n");
    print_frequencies(&frequencies);
    printf("\n");

    word_mask curr_target_mask;
    memcpy(&curr_target_mask, &target_mask, sizeof(word_mask));
    int curr_target_score = score_mask(&curr_target_mask);

    printf("Target mask (with %d remaining):\n", curr_target_score);
    print_mask(&curr_target_mask);
    printf("\n");

    int num_words = 0;
    int guesses[MAX_GUESSES] = {0};
    while (curr_target_score > 0)
    {
        int best_i = 0;
        int best_score = score_candidate(&candidates[0], &curr_target_mask, &frequencies);
        int tied = 0;
        for (int c = 1; c < candidate_len; c++)
        {
            int score = score_candidate(&candidates[c], &curr_target_mask, &frequencies);
            if (score < best_score)
            {
                best_score = score;
                best_i = c;
                tied = 0;
            }
            else if (score == best_score)
            {
                tied++;
            }
            // if (score <= best_score)
            // {
            //     best_score = score;
            //     best_i = c;
            //     if (score == best_score)
            //     {
            //         tied++;
            //     }
            //     else
            //     {
            //         tied = 0;
            //     }
            // }
        }
        printf("Found best candidate ");
        print_mask_word(&candidates[best_i]);
        printf(" [%d] with score %d", best_i, best_score);
        if (tied > 0)
            printf(" (tied with %d others)", tied);
        printf("\n");

        apply_mask(&curr_target_mask, &candidates[best_i]);
        curr_target_score = score_mask(&curr_target_mask);

        guesses[num_words] = best_i;
        num_words++;

        printf("New target mask (with %d remaining after %d guesses):\n", curr_target_score, num_words);
        print_mask(&curr_target_mask);
        printf("\n");

        if (num_words > 50)
            break;
    }

    printf("The %d used words got a score of %d (lower is better, 0 is perfect):\n\n", num_words, curr_target_score);
    for (int i = 0; i < num_words; i++)
    {
        print_mask_word(&candidates[guesses[i]]);
        printf(" ");
    }

    printf("\n\nPaste this into your the browser console of https://everydle.jakeo.dev/play to use them:\n\n");
    printf("(async()=>{let w=(t)=>new Promise(r=>setTimeout(r,t)),e=(key)=>window.dispatchEvent(new KeyboardEvent('keydown',{key}));for(let i of [");
    for (int i = 0; i < num_words; i++)
    {
        printf("'");
        print_mask_word(&candidates[guesses[i]]);
        printf("',");
    }
    printf("]){i.split('').forEach(e);await w(100);e('Enter');await w(100)}})()");
    printf("\n");

    return 0;
}
