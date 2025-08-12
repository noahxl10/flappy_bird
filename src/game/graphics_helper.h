#ifndef GRAPHICS_HELPER_H
#define GRAPHICS_HELPER_H

#include <SDL.h>
#include <SDL_ttf.h>

void draw_grid(SDL_Renderer* renderer, int screen_width, int screen_height, int spacing);
void draw_text(SDL_Renderer* renderer, TTF_Font* font, const char* message, int x, int y, SDL_Color color);

#endif /* GRAPHICS_HELPER_H */