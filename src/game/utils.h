#ifndef UTILS_H
#define UTILS_H

#include "bird.h"
#include "pipe.h"

void seed_random();

int random_in_range(int min, int max);

float rand_float_range(float min, float max);

bool check_if_bird_hits_rectangle(Rectangle *rect, Bird *bird);

bool check_if_bird_hits_pipe_pair(PipePair *pair, Bird *bird);

void score_counter(Rectangle *rect, Bird *bird, int *score);


#endif /* BIRD_H */