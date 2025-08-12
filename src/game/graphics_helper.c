#include "graphics_helper.h"
#include <SDL.h>
#include <SDL_ttf.h>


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