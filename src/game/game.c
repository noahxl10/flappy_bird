#include "game.h"
#include "constants.h"
#include "utils.h"
#include "graphics_helper.h"
#include <stdio.h>


int init_game(GameState* game) {
    // Initialize SDL and TTF
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }

    if (TTF_Init() == -1) {
        printf("TTF_Init failed: %s\n", TTF_GetError());
        SDL_Quit();
        return 0;
    }

    // Build UI window
    game->window = SDL_CreateWindow("Bird Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

    if (!game->window) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 0;
    }

    // Create rendering
    game->renderer = SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED);
    if (!game->renderer) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(game->window);
        TTF_Quit();
        SDL_Quit();
        return 0;
    }

    // Load score font
    game->font = TTF_OpenFont("/System/Library/Fonts/Supplemental/Arial.ttf", 24);
    if (!game->font) {
        printf("Failed to load font: %s\n", TTF_GetError());
        SDL_DestroyRenderer(game->renderer);
        SDL_DestroyWindow(game->window);
        TTF_Quit();
        SDL_Quit();
        return 0;
    }

    // Init game state
    game->bird = (Bird){0, 0, BIRD_SIZE, BIRD_SIZE, 0, 0, 0, 0};
    update_bird_position(&game->bird, 300.0, SCREEN_HEIGHT / 2.0);

    // Init pipe pairs (3 pipes to start)
    game->pipe_pairs[0] = create_pipe_pair(600);
    game->pipe_pairs[1] = create_pipe_pair(800);
    game->pipe_pairs[2] = create_pipe_pair(1000);

    // Init game vars
    game->score = 0;
    game->velocity = 0.0;
    game->force_acting_on_bird = 0;
    game->bird_falling = 1;
    game->new_elapsed_time = 0.0;
    game->spacebar_count = 0;
    game->refresh_rate = 16;
    game->running = true;

    seed_random();

    return 1; // return success, game is still running.
}


void cleanup_game(GameState* game) {
    if (game->font) TTF_CloseFont(game->font);
    if (game->renderer) SDL_DestroyRenderer(game->renderer);
    if (game->window) SDL_DestroyWindow(game->window);
    TTF_Quit();
    SDL_Quit();
}


void handle_events(GameState* game) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            game->running = false;
        }
        else if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_SPACE) {
                game->spacebar_count++;
                if (game->spacebar_count == 1) {
                    game->force_acting_on_bird = 1;
                    game->bird_falling = 1;
                    game->velocity = 0.0;
                }
                if (game->spacebar_count > 1) {
                    game->velocity = -30.0;
                    game->bird_falling = 0;
                }
            }
            else if (event.key.keysym.sym == SDLK_q) {
                game->running = false;
            }
        }
    }
}


void update_game(GameState* game) {
    // Update the game state physics (bird state)
    if (game->force_acting_on_bird) {
        if (game->bird_falling) {
            game->velocity += GRAVITY * TIME_STEP;
            update_bird_position(&game->bird, 0.0, game->velocity * TIME_STEP);
        }

        if ((game->bird.y > FLOOR) & (game->bird_falling == 1)) {
            game->bird_falling = 0;
            game->velocity = ELASTICITY * -game->velocity;
            game->new_elapsed_time = 0.0;
        }

        if (game->bird_falling == 0) {
            game->velocity += GRAVITY * TIME_STEP;
            update_bird_position(&game->bird, 0.0, game->velocity * TIME_STEP);
            if (game->velocity > 0) {
                game->bird_falling = 1;
                game->velocity = 0;
            }
        }
    }

    // Check collisions with all pipe pairs
    bool collision = false;
    for (int i = 0; i < 3; i++) {
        if (!check_if_bird_hits_pipe_pair(&game->pipe_pairs[i], &game->bird)) {
            collision = true;
            break;
        }
    }

    if (collision) {
        game->running = false;
    }

    update_bird_position(&game->bird, 0.0, 0.0);

    // Update pipe positions and scoring
    for (int i = 0; i < 3; i++) {
        update_pipe_pair_position(&game->pipe_pairs[i], -SCROLLER_SPEED, 0.0);

        // Score counter
        if (!game->pipe_pairs[i].scored && game->pipe_pairs[i].upper.x < game->bird.x) {
            game->score++;
            game->pipe_pairs[i].scored = 1;
            printf("score %02d\n", game->score);
        }

        // Reset pipes that are off screen
        check_pipe_pair_off_screen(&game->pipe_pairs[i]);
    }
}


void render_game(GameState* game) {
    // Clear screen
    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
    SDL_RenderClear(game->renderer);

    // Draw grid
    draw_grid(game->renderer, SCREEN_WIDTH, SCREEN_HEIGHT, 50);

    // Draw bird
    draw_bird(&game->bird, game->renderer);

    // Draw pipe pairs
    for (int i = 0; i < 3; i++) {
        draw_pipe_pair(&game->pipe_pairs[i], game->renderer);
    }

    // Draw score
    SDL_Color white = {255, 255, 255, 255};
    char score_text[32];
    snprintf(score_text, sizeof(score_text), "Score: %02d", game->score);
    draw_text(game->renderer, game->font, score_text, 100, 50, white);

    // Present to screen
    SDL_RenderPresent(game->renderer);
}


void run_game_loop(GameState* game) {
    while (game->running) {
        handle_events(game);
        update_game(game);
        render_game(game);
        SDL_Delay(game->refresh_rate);
    }
}