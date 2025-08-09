#include <SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdlib.h>  // for rand, srand
#include <time.h>    // for time
#include "bird.h"
#include "pipe.h"
#include "constants.h"
#include "utils.h"


int score = 0;
float elapsed_time = 0.0;
float velocity = 0.0;
int force_acting_on_bird = 0;
int bird_falling = 1;
float new_elapsed_time = 0.0;
int spacebar_count = 0;
int SUCCESS_COUNTER = 0;


void draw_grid(SDL_Renderer* renderer, int screen_width, int screen_height, int spacing) {
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255); // Light gray

    // Vertical lines
    for (int x = 0; x <= screen_width; x += spacing) {
        SDL_RenderDrawLine(renderer, x, 0, x, screen_height);
    }

    // Horizontal lines
    for (int y = 0; y <= screen_height; y += spacing) {
        SDL_RenderDrawLine(renderer, 0, y, screen_width, y);
    }
}

void draw_text(SDL_Renderer* renderer, TTF_Font* font, const char* message, int x, int y, SDL_Color color) {
    SDL_Surface* surface = TTF_RenderText_Solid(font, message, color);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    
    SDL_Rect dst = { x, y, surface->w, surface->h };
    SDL_FreeSurface(surface);

    SDL_RenderCopy(renderer, texture, NULL, &dst);
    SDL_DestroyTexture(texture);
}

//// GENERAL FUNCTIONS
// Create three pipe pairs with different starting positions
PipePair pipe_pairs[3];

Bird bird = {0, 0, BIRD_SIZE, BIRD_SIZE, 0, 0, 0, 0};

int refresh_rate = 16;


int main() {
    if (TTF_Init() == -1) {
        printf("TTF_Init failed: %s\n", TTF_GetError());
        return 1;
    }

    TTF_Font* font = TTF_OpenFont("/System/Library/Fonts/Supplemental/Arial.ttf", 24);
    if (!font) {
        printf("Failed to load font: %s\n", TTF_GetError());
        return 1;
    }

    seed_random();

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("bird Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Initialize the bird position
    update_bird_position(&bird, 300.0, SCREEN_HEIGHT / 2.0);
    
    // Initialize the pipe pairs at different positions
    pipe_pairs[0] = create_pipe_pair(600);
    pipe_pairs[1] = create_pipe_pair(800);
    pipe_pairs[2] = create_pipe_pair(1000);

    bool running = true;
    SDL_Event event;

    while (running) {

        // Event handling
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_SPACE) {
                    spacebar_count += 1;
                    if (spacebar_count == 1) {
                        force_acting_on_bird = 1;
                        bird_falling = 1;
                        velocity = 0.0;
                    }
                    if (spacebar_count > 1) { 
                        velocity = -30.0;
                        bird_falling = 0;
                    }
                }
                else if (event.key.keysym.sym == SDLK_q) {
                    running = false;
                }
            }
        }

        if (force_acting_on_bird) {
            if (bird_falling) {
                velocity += GRAVITY * TIME_STEP;
                update_bird_position(&bird, 0.0, velocity * TIME_STEP);
            }

            if ((bird.y > FLOOR) & (bird_falling == 1)) {
                bird_falling = 0;
                velocity = ELASTICITY * -velocity;
                new_elapsed_time = 0.0;
            }

            if (bird_falling == 0) {
                velocity += GRAVITY * TIME_STEP;
                update_bird_position(&bird, 0.0, velocity * TIME_STEP);
                 if (velocity > 0) {
                    bird_falling = 1;
                    velocity = 0;
                }
            }
        }

        // Clear screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black background
        SDL_RenderClear(renderer);

        // draw grid
        draw_grid(renderer, SCREEN_WIDTH, SCREEN_HEIGHT, 50);


        // Draw the bird
        draw_bird(&bird, renderer);


        // DRAW EVIL PIPE PAIRS
        for (int i = 0; i < 3; i++) {
            draw_pipe_pair(&pipe_pairs[i], renderer);
        }


        // DRAW SCORE
        SDL_Color white = {255, 255, 255, 255};
        char score_text[32];
        snprintf(score_text, sizeof(score_text), "Score: %02d", SUCCESS_COUNTER);

        draw_text(renderer, font, score_text, 100, 50, white);

        // Check collisions with all pipe pairs
        bool collision = false;
        for (int i = 0; i < 3; i++) {
            if (!check_if_bird_hits_pipe_pair(&pipe_pairs[i], &bird)) {
                collision = true;
                break;
            }
        }
        
        if (collision) {
            running = false;   // quit the main loop
            // refresh_rate = 10000000;
        }
        // else {
        //     refresh_rate = loop_time;
        // }
        
         // SCROLL ALL OBJECTS
        // if (!running) {

        // }
        update_bird_position(&bird, 0.0, 0.0);

        // Update positions of all pipe pairs
        for (int i = 0; i < 3; i++) {
            update_pipe_pair_position(&pipe_pairs[i], -SCROLLER_SPEED, 0.0);
            
            // Score counter - only need to check one pipe from each pair
            // (checking if pipe hasn't been scored yet and bird has passed it)
            if (!pipe_pairs[i].scored && pipe_pairs[i].upper.x < bird.x) {
                SUCCESS_COUNTER++;
                pipe_pairs[i].scored = 1;
                printf("score %02d\n", SUCCESS_COUNTER);
            }
            
            // Check if pipes are off screen and reset them
            check_pipe_pair_off_screen(&pipe_pairs[i]);
        }

        // Update screen
        SDL_RenderPresent(renderer);

        // If bird runs into rectangle coordinates, dead
       

        SDL_Delay(refresh_rate); // ~30 FPS // delaying 33 ms
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    TTF_CloseFont(font);
    TTF_Quit();
    return 0;
}

// physics of a bird
// 


// float calculate_velocity(float impact_velocity, float restitution) {
//     // Reverse direction and apply restitution coefficient
//     if (bird_falling) { 
//         // cap velocity
//         if (velocity > max_velocity) {
//             velocity = max_velocity;
//         }
//     }
//     else {
//         if (velocity < m_velocity) {
//             velocity = max_velocity;
//         }
//     }
    
//     float bounce_velocity = -restitution * impact_velocity;
//     return bounce_velocity;
// }