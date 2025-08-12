#include "pipe.h"
#include "constants.h"
#include "utils.h"


void update_rectangle_position(Rectangle *rect, float dx, float dy)
{
    if (!rect) return;

    rect->x += dx;
    rect->y += dy;

    /* horizontal bounds */
    rect->outer_x_pos = rect->x + rect->w;
    rect->outer_x_neg = rect->x;

    /* vertical bounds (same math for upper & lower pipes here) */
    rect->outer_y_pos = rect->y;
    rect->outer_y_neg = rect->y + rect->h;
}


void draw_rectangle(const Rectangle *rect, SDL_Renderer *renderer)
{
    if (!rect || !renderer) return;

    SDL_Rect sdl_rect = {
        (int)rect->x,
        (int)rect->y,
        (int)rect->w,
        (int)rect->h
    };

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &sdl_rect);
}


void check_off_screen(Rectangle *rect) {
    if (rect->x < -10) {
        rect->x = (float)random_in_range(600, 850);
        rect->h = (float)random_in_range(200, RECTANGLE_MAX_HEIGHT+40);
        int x = random_in_range(0,2);
        if (x==1){
            // upper
            rect->is_upper = true;
            rect->y = 0;
        }
        if (x==0) {
            // lower
            rect->is_upper = false;
            rect->y = (SCREEN_HEIGHT-rect->h);
        }
            
        rect->scored = 0;
    }
}


Rectangle generate_upper_rectangle(int starting_x) {
    int opening = random_in_range(MIN_OPENING, MIN_OPENING + 50);

    float upper_pipe_height = (SCREEN_HEIGHT - opening)/rand_float_range(2.0, 3.0);

    Rectangle rect = {
        starting_x, // x
        0, // y
        RECTANGLE_WIDTH, 
        upper_pipe_height, 
        0.0, 
        0.0, 
        0.0, 
        0.0, 
        true, 
        0
    };
    return rect;
}


Rectangle generate_lower_rectangle(const Rectangle *upper_rect){

    float h = (SCREEN_HEIGHT - MIN_OPENING - upper_rect->h);

    Rectangle rect = {
        upper_rect->x, // x
        (SCREEN_HEIGHT-h), //y
        RECTANGLE_WIDTH, // w
        h, // h
        0.0, 
        0.0, 
        0.0, 
        0.0, 
        false, 
        0

    };
    return rect;
}


PipePair create_pipe_pair(int starting_x) {
    PipePair pair;
    
    // Create the upper pipe first
    pair.upper = generate_upper_rectangle(starting_x);
    
    // Then generate the lower pipe based on the upper pipe
    pair.lower = generate_lower_rectangle(&pair.upper);
    
    // Initialize the pair's score tracking
    pair.scored = 0;
    
    // Update the bounds of both pipes
    update_rectangle_position(&pair.upper, 0, 0);
    update_rectangle_position(&pair.lower, 0, 0);
    
    return pair;
}


void update_pipe_pair_position(PipePair *pair, float dx, float dy) {
    if (!pair) return;
    
    // Update both pipes
    update_rectangle_position(&pair->upper, dx, dy);
    update_rectangle_position(&pair->lower, dx, dy);
}


void draw_pipe_pair(const PipePair *pair, SDL_Renderer *renderer) {
    if (!pair || !renderer) return;
    
    // Draw both pipes
    draw_rectangle(&pair->upper, renderer);
    draw_rectangle(&pair->lower, renderer);
}


void check_pipe_pair_off_screen(PipePair *pair) {
    if (!pair) return;
    
    // Check if the pair is off screen (just check one pipe since they move together)
    if (pair->upper.x < -10) {
        // Create a new pipe pair at a random position
        int new_x = random_in_range(600, 850);
        
        // Create a new upper pipe
        Rectangle upper = generate_upper_rectangle(new_x);
        pair->upper = upper;
        
        // Create a matching lower pipe
        pair->lower = generate_lower_rectangle(&pair->upper);
        
        // Reset the score flag
        pair->scored = 0;
        
        // Update the bounds of both pipes
        update_rectangle_position(&pair->upper, 0, 0);
        update_rectangle_position(&pair->lower, 0, 0);
    }
}
