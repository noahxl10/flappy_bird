#include <stdio.h>
#include "metal_graphics.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

int main(int argc, const char * argv[]) {
    // Initialize Metal context
    MetalContext* context = metal_init("Metal Graphics Example", WINDOW_WIDTH, WINDOW_HEIGHT);
    if (!context) {
        printf("Failed to initialize Metal context\n");
        return 1;
    }
    
    // Main loop
    while (!metal_should_close(context)) {
        // Process events
        metal_process_events(context);
        
        // Begin frame
        metal_begin_frame(context);
        
        // Clear the screen with black
        Color clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
        metal_clear(context, clearColor);
        
        // Draw a red rectangle
        MetalRect rect1 = {200.0f, 150.0f, 100.0f, 100.0f};
        Color redColor = {1.0f, 0.0f, 0.0f, 1.0f};
        metal_draw_rect(context, rect1, redColor);
        
        // Draw a blue rectangle
        MetalRect rect2 = {400.0f, 300.0f, 150.0f, 75.0f};
        Color blueColor = {0.0f, 0.0f, 1.0f, 1.0f};
        metal_draw_rect(context, rect2, blueColor);
        
        // Draw text
        Color whiteColor = {1.0f, 1.0f, 1.0f, 1.0f};
        metal_draw_text(context, "Metal Graphics Example", 100.0f, 50.0f, 24.0f, whiteColor);
        
        // Check for key presses
        if (metal_is_key_pressed(context, KEY_Q) || metal_is_key_pressed(context, KEY_ESCAPE)) {
            break;
        }
        
        // Space key press shows a green rectangle
        if (metal_is_key_pressed(context, KEY_SPACE)) {
            MetalRect rect3 = {300.0f, 250.0f, 80.0f, 80.0f};
            Color greenColor = {0.0f, 1.0f, 0.0f, 1.0f};
            metal_draw_rect(context, rect3, greenColor);
        }
        
        // End frame
        metal_end_frame(context);
    }
    
    // Cleanup
    metal_cleanup(context);
    
    return 0;
}