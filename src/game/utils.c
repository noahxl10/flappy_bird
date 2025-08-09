#include "utils.h"
#include <stdbool.h>
#include <stdlib.h>  // for rand, srand
#include <time.h>    // for time
#include "bird.h"
#include "pipe.h"

void seed_random() {
    srand((unsigned int) time(NULL));
}

// Returns a random number between min and max (inclusive)
int random_in_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

/* Generate a random float in [min, max) */
float rand_float_range(float min, float max) {
    /* Protect against bad input */
    if (max <= min) {
        return min;                // or handle error as you prefer
    }

    /* (float)rand() / RAND_MAX is in [0.0, 1.0] */
    float scale = (float)rand() / (float)RAND_MAX;
    return min + scale * (max - min);
}

bool check_if_bird_hits_rectangle(Rectangle* rect, Bird* bird) {
    if (
        (
            // (ball->outer_x_pos > rect->outer_x_neg) 
            (
                (bird->outer_x_pos > rect->outer_x_neg) &&
                (bird->outer_x_pos < rect->outer_x_pos)
            ) ||
            (
                (bird->outer_x_neg < rect->outer_x_pos) &&
                (bird->outer_x_neg > rect->outer_x_neg)
            )
            // && (bird->outer_x_neg < rect->outer_x_pos)
        ) &&
        (
            (
                (bird->outer_y_pos < rect->outer_y_neg) &&
                (bird->outer_y_pos > rect->outer_y_pos)
            ) ||
            (
                (bird->outer_x_neg > rect->outer_x_pos) &&
                (bird->outer_x_neg < rect->outer_x_neg)
            )

            // (bird->outer_y_pos < rect->outer_y_pos) ||

            // (bird->outer_y_neg > rect->outer_y_neg)
            // (bird->outer_y_pos > rect->outer_y_neg)
            // (bird->outer_y_neg < rect->outer_y_pos)
        )
    ) {
        printf(
            "bird_x+: %.2f > rect_x-: %.2f && bird_x-: %.2f < rect_x+: %.2f && "
            "bird_y+: %.2f > rect_y-: %.2f && bird_y-: %.2f < rect_y+: %.2f\n",
            bird->outer_x_pos, rect->outer_x_neg,
            bird->outer_x_neg, rect->outer_x_pos,
            bird->outer_y_pos, rect->outer_y_neg,
            bird->outer_y_neg, rect->outer_y_pos
        );
        return false;
    }
    else {
        return true;
    }
}

bool check_if_bird_hits_pipe_pair(PipePair* pair, Bird* bird) {
    if (!pair || !bird) return true; // Safety check
    
    // Check collision with both pipes in the pair
    bool upper_safe = check_if_bird_hits_rectangle(&pair->upper, bird);
    bool lower_safe = check_if_bird_hits_rectangle(&pair->lower, bird);
    
    // Return false if there's a collision with either pipe
    return upper_safe && lower_safe;
}

// Y GROWS DOWNWARD Y GROWS DOWNWARD

void score_counter(Rectangle* rect, Bird* bird, int* score) {
    if ((rect->x < bird->x) && (rect->scored == 0)) {
        (*score) += 1;  // dereference the pointer to increment value
        printf("score %02d\n", *score);  // print the value, not the pointer
        rect->scored = 1;
    }
}