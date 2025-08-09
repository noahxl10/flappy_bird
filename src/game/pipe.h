#ifndef PIPE_H
#define PIPE_H

#include <stdbool.h>
#include <SDL.h>   /* adjust to <SDL.h> if your include path differs */

/* The "pipe" rectangle that scrolls across the screen */
typedef struct {
    float x, y;                /* upper-left corner in world coords          */
    float w, h;                /* width & height                             */

    /* cached outer bounds (updated each frame) */
    float outer_x_pos;         /* right edge  */
    float outer_x_neg;         /* left edge   */
    float outer_y_pos;         /* top edge    */
    float outer_y_neg;         /* bottom edge */

    bool  is_upper;            /* true = top pipe, false = bottom pipe       */
    int   scored;              /* 0 = not yet counted, 1 = score awarded     */
} Rectangle;

/* A pair of pipes (upper and lower) that move together */
typedef struct {
    Rectangle upper;           /* Top pipe */
    Rectangle lower;           /* Bottom pipe */
    int scored;                /* 0 = not yet counted, 1 = score awarded */
} PipePair;

/* Move the pipe by (dx, dy) and refresh its cached bounds */
void update_rectangle_position(Rectangle *rect, float dx, float dy);

/* Render the pipe in solid red (RGBA 255,0,0,255) */
void draw_rectangle(const Rectangle *rect, SDL_Renderer *renderer);

void check_off_screen(Rectangle *rect);

Rectangle generate_upper_rectangle(int starting_x);

Rectangle generate_lower_rectangle(const Rectangle *upper_rect);

/* Create a new pipe pair at the specified x position */
PipePair create_pipe_pair(int starting_x);

/* Update the position of a pipe pair */
void update_pipe_pair_position(PipePair *pair, float dx, float dy);

/* Draw both pipes in a pair */
void draw_pipe_pair(const PipePair *pair, SDL_Renderer *renderer);

/* Check if the pipe pair is off screen and reset it if needed */
void check_pipe_pair_off_screen(PipePair *pair);

#endif /* PIPE_H */