#include "bird.h"


void update_bird_position(Bird *bird, float dx, float dy)
{
    if (!bird) return;

    bird->x += dx;
    bird->y += dy;

    /* Use the bird's actual width/height to update bounds */
    bird->outer_x_pos = bird->x + bird->w;
    bird->outer_x_neg = bird->x;
    bird->outer_y_pos = bird->y;
    bird->outer_y_neg = bird->y + bird->h;
}


void draw_bird(const Bird *bird, SDL_Renderer *renderer)
{
    if (!bird || !renderer) return;

    SDL_Rect sdl_rect = {
        (int)bird->x,
        (int)bird->y,
        (int)bird->w,
        (int)bird->h
    };

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); /* red */
    SDL_RenderFillRect(renderer, &sdl_rect);
}
