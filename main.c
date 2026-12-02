#include <stdlib.h>
#include <sys/types.h>
#include "util.h"

int main()
{

    // Assemble target mask

    word_mask target_mask = assemble_target_mask("answers.txt");

    printf("Target Mask:\n");
    print_mask(&target_mask);
    printf("\n");

    // Assemble candidate mask array

    int candidate_len = 0;
    word_mask *candidates = assemble_candidate_masks("answers.txt", &candidate_len);
    printf("Parsed %d candidates\n\n", candidate_len);

    // Testing with a few candidates to make sure masks are applied correctly
    // Full loop of all 41k values takes ~1ms
    word_mask curr_target_mask;
    memcpy(&curr_target_mask, &target_mask, sizeof(word_mask));
    for (int i = 0; i < candidate_len; i += 100)
    {
        printf("Applying mask of ");
        print_mask_word(&candidates[i]);
        printf("\n");
        print_mask(&candidates[i]);

        apply_mask(&curr_target_mask, &candidates[i]);

        printf("Resulting mask:\n");
        print_mask(&curr_target_mask);

        printf("Score: %d\n\n", score(&curr_target_mask));
    }

    return 0;
}
