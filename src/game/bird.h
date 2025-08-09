#ifndef BIRD_H
#define BIRD_H

#include <SDL.h>   /* adjust to <SDL.h> if your include path differs */

/* Change this if you want a fixed square size for every bird */

typedef struct {
    float x, y;                /* upper-left corner in world coords  */
    float w, h;                /* width & height (can be BIRD_SIZE)  */

    /* cached bounds for quick collision tests */
    float outer_x_pos;         /* right edge  */
    float outer_x_neg;         /* left edge   */
    float outer_y_pos;         /* top edge    */
    float outer_y_neg;         /* bottom edge */
} Bird;

/* Move the bird by (dx, dy) and refresh its cached bounds */
void update_bird_position(Bird *bird, float dx, float dy);

/* Render the bird as a solid red rectangle */
void draw_bird(const Bird *bird, SDL_Renderer *renderer);

#endif /* BIRD_H */
