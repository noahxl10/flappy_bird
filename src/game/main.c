#include "game.h"
#include <stdio.h>

int main() {
    // init game state
    GameState game = {0};

    // initialize game and check if it failed
    if (!init_game(&game)) {
        printf("Failed to initialize game\n");
        return 1;
    }

    // run main game loop
    run_game_loop(&game);

    // game ended, cleanup graphics objects
    cleanup_game(&game);

    return 0;
}