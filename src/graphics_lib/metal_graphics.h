#ifndef METAL_GRAPHICS_H
#define METAL_GRAPHICS_H

#include <stdbool.h>

// Forward declarations for Objective-C types (keeping C interface)
typedef struct MetalContext MetalContext;
typedef struct Texture Texture;

// Color structure
typedef struct {
    float r, g, b, a;  // 0.0 - 1.0 range
} Color;

// Rectangle structure
typedef struct {
    float x, y;
    float width, height;
} MetalRect;

// Initialize the Metal rendering system
MetalContext* metal_init(const char* window_title, int width, int height);

// Clean up and destroy Metal context
void metal_cleanup(MetalContext* context);

// Begin a new frame for rendering
void metal_begin_frame(MetalContext* context);

// End the current frame and present to screen
void metal_end_frame(MetalContext* context);

// Clear the screen with specified color
void metal_clear(MetalContext* context, Color color);

// Draw a filled rectangle
void metal_draw_rect(MetalContext* context, MetalRect rect, Color color);

// Load a texture from file
Texture* metal_load_texture(MetalContext* context, const char* filename);

// Draw a texture
void metal_draw_texture(MetalContext* context, Texture* texture, MetalRect dest_rect);

// Free a texture
void metal_free_texture(Texture* texture);

// Draw text
void metal_draw_text(MetalContext* context, const char* text, float x, float y, float size, Color color);

// Check if the window should close (e.g., user clicked close button)
bool metal_should_close(MetalContext* context);

// Process events
void metal_process_events(MetalContext* context);

// Get if a key is pressed
bool metal_is_key_pressed(MetalContext* context, int key_code);

// Key codes for common keys
enum KeyCodes {
    KEY_SPACE = 49,
    KEY_Q = 12,
    KEY_ESCAPE = 53
};

#endif /* METAL_GRAPHICS_H */