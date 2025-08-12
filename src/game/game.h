#ifndef GAME_H
#define GAME_H

#include <SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include "bird.h"
#include "pipe.h"

typedef struct {
    // objects used
    Bird bird;
    PipePair pipe_pairs[3];

    // game state vars
    int score;
    float velocity;
    int force_acting_on_bird;
    int bird_falling;
    float new_elapsed_time;
    int spacebar_count;
    int refresh_rate;

    // SDL objects
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;

    bool running;
} GameState;

int init_game(GameState* game);
void cleanup_game(GameState* game);
void handle_events(GameState* game);
void update_game(GameState* game);
void render_game(GameState* game);
void run_game_loop(GameState* game);

#endif /* GAME_H */