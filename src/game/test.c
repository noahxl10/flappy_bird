#include <SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdlib.h>  // for rand, srand
#include <time.h>    // for time



void seed_random() {
    srand((unsigned int) time(NULL));
}


// Returns a random number between min and max (inclusive)
int random_in_range(int min, int max) {
    return min + rand() % (max - min + 1);
}


int main() {
    seed_random();
    for (int i = 0; i < 5; i++) {
        int x = random_in_range(0,2);
        printf("%20d \n", x);
    }
    

    return 0;
}