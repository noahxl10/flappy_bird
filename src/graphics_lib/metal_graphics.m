#import <Cocoa/Cocoa.h>
#import <Metal/Metal.h>
#import <MetalKit/MetalKit.h>
#import <QuartzCore/CAMetalLayer.h>
#import <CoreText/CoreText.h>
#include "metal_graphics.h"

// Forward declaration
static id<MTLLibrary> createShaderLibrary(id<MTLDevice> device);

// Key handling for window
@interface KeyHandler : NSObject
@property (nonatomic, strong) NSMutableSet *pressedKeys;
@end

@implementation KeyHandler
- (instancetype)init {
    self = [super init];
    if (self) {
        _pressedKeys = [NSMutableSet new];
    }
    return self;
}

- (void)keyDown:(NSEvent *)event {
    [_pressedKeys addObject:@(event.keyCode)];
}

- (void)keyUp:(NSEvent *)event {
    [_pressedKeys removeObject:@(event.keyCode)];
}

- (BOOL)isKeyPressed:(int)keyCode {
    return [_pressedKeys containsObject:@(keyCode)];
}
@end

// Custom NSWindow subclass to handle key events
@interface GameWindow : NSWindow
@property (nonatomic, strong) KeyHandler *keyHandler;
@end

@implementation GameWindow
- (void)keyDown:(NSEvent *)event {
    [self.keyHandler keyDown:event];
    [super keyDown:event];
}

- (void)keyUp:(NSEvent *)event {
    [self.keyHandler keyUp:event];
    [super keyUp:event];
}
@end

// Metal view delegate
@interface MetalViewDelegate : NSObject <MTKViewDelegate>
@property (nonatomic, strong) id<MTLDevice> device;
@property (nonatomic, strong) id<MTLCommandQueue> commandQueue;
@property (nonatomic, strong) id<MTLRenderPipelineState> pipelineState;
@property (nonatomic, strong) id<MTLBuffer> vertexBuffer;
@property (nonatomic, strong) id<MTLBuffer> indexBuffer;
@property (nonatomic, strong) NSMutableArray *rectanglesToDraw;
@property (nonatomic, strong) NSMutableArray *texturesToDraw;
@end

@implementation MetalViewDelegate

- (instancetype)initWithMetalDevice:(id<MTLDevice>)device {
    self = [super init];
    if (self) {
        _device = device;
        _commandQueue = [device newCommandQueue];
        _rectanglesToDraw = [NSMutableArray new];
        _texturesToDraw = [NSMutableArray new];
        [self createPipelineState];
        [self createBuffers];
    }
    return self;
}

- (void)createPipelineState {
    // Load our compiled shader library
    id<MTLLibrary> defaultLibrary = createShaderLibrary(_device);
    if (!defaultLibrary) {
        NSLog(@"Failed to create Metal library");
        return;
    }
    
    // Get vertex and fragment functions
    id<MTLFunction> vertexFunction = [defaultLibrary newFunctionWithName:@"vertexShader"];
    id<MTLFunction> fragmentFunction = [defaultLibrary newFunctionWithName:@"fragmentShader"];
    
    // Set up render pipeline descriptor
    MTLRenderPipelineDescriptor *pipelineStateDescriptor = [[MTLRenderPipelineDescriptor alloc] init];
    pipelineStateDescriptor.vertexFunction = vertexFunction;
    pipelineStateDescriptor.fragmentFunction = fragmentFunction;
    pipelineStateDescriptor.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
    pipelineStateDescriptor.colorAttachments[0].blendingEnabled = YES;
    pipelineStateDescriptor.colorAttachments[0].rgbBlendOperation = MTLBlendOperationAdd;
    pipelineStateDescriptor.colorAttachments[0].alphaBlendOperation = MTLBlendOperationAdd;
    pipelineStateDescriptor.colorAttachments[0].sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
    pipelineStateDescriptor.colorAttachments[0].sourceAlphaBlendFactor = MTLBlendFactorSourceAlpha;
    pipelineStateDescriptor.colorAttachments[0].destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
    pipelineStateDescriptor.colorAttachments[0].destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
    
    // Create pipeline state
    NSError *error = nil;
    _pipelineState = [_device newRenderPipelineStateWithDescriptor:pipelineStateDescriptor error:&error];
    if (!_pipelineState) {
        NSLog(@"Failed to create pipeline state: %@", error);
    }
}

- (void)createBuffers {
    // We'll create these as needed per frame
}

- (void)mtkView:(MTKView *)view drawableSizeWillChange:(CGSize)size {
    // Handle window resize if needed
}

- (void)clearQueuedDrawCommands {
    [_rectanglesToDraw removeAllObjects];
    [_texturesToDraw removeAllObjects];
}

typedef struct {
    vector_float2 position;
    vector_float4 color;
    vector_float2 textureCoordinate;
} Vertex;

- (void)drawInMTKView:(MTKView *)view {
    // Get a drawable and command buffer
    id<CAMetalDrawable> drawable = view.currentDrawable;
    id<MTLCommandBuffer> commandBuffer = [_commandQueue commandBuffer];
    
    // Set up render pass
    MTLRenderPassDescriptor *renderPassDescriptor = view.currentRenderPassDescriptor;
    if (renderPassDescriptor != nil) {
        id<MTLRenderCommandEncoder> renderEncoder = [commandBuffer renderCommandEncoderWithDescriptor:renderPassDescriptor];
        [renderEncoder setRenderPipelineState:_pipelineState];
        
        // Draw all queued rectangles
        for (NSDictionary *rectData in _rectanglesToDraw) {
            MetalRect rect;
            Color color;
            [rectData[@"rect"] getValue:&rect];
            [rectData[@"color"] getValue:&color];
            [self drawRect:rect color:color encoder:renderEncoder view:view];
        }
        
        // Draw all queued textures
        for (NSDictionary *texData in _texturesToDraw) {
            MetalRect rect;
            [texData[@"rect"] getValue:&rect];
            [self drawTexture:texData[@"texture"] rect:rect encoder:renderEncoder];
        }
        
        [renderEncoder endEncoding];
        
        // Present drawable
        [commandBuffer presentDrawable:drawable];
    }
    
    [commandBuffer commit];
    
    // Clear the drawing queues after rendering
    [self clearQueuedDrawCommands];
}

- (void)drawRect:(MetalRect)rect color:(Color)color encoder:(id<MTLRenderCommandEncoder>)encoder view:(MTKView *)view {
    // Convert coordinates to Metal's normalized device coordinates
    float viewWidth = view.drawableSize.width;
    float viewHeight = view.drawableSize.height;
    
    float x1 = (2.0f * rect.x / viewWidth) - 1.0f;
    float y1 = 1.0f - (2.0f * rect.y / viewHeight);
    float x2 = (2.0f * (rect.x + rect.width) / viewWidth) - 1.0f;
    float y2 = 1.0f - (2.0f * (rect.y + rect.height) / viewHeight);
    
    // Create vertices for a quad
    Vertex vertices[] = {
        { {x1, y1}, {color.r, color.g, color.b, color.a}, {0, 0} }, // Top Left
        { {x2, y1}, {color.r, color.g, color.b, color.a}, {1, 0} }, // Top Right
        { {x1, y2}, {color.r, color.g, color.b, color.a}, {0, 1} }, // Bottom Left
        { {x2, y2}, {color.r, color.g, color.b, color.a}, {1, 1} }  // Bottom Right
    };
    
    // Create indices for triangle strip
    uint16_t indices[] = {
        0, 1, 2, 3
    };
    
    // Create buffers
    id<MTLBuffer> vertexBuffer = [_device newBufferWithBytes:vertices length:sizeof(vertices) options:MTLResourceStorageModeShared];
    id<MTLBuffer> indexBuffer = [_device newBufferWithBytes:indices length:sizeof(indices) options:MTLResourceStorageModeShared];
    
    // Set vertex buffer and draw
    [encoder setVertexBuffer:vertexBuffer offset:0 atIndex:0];
    [encoder drawIndexedPrimitives:MTLPrimitiveTypeTriangleStrip 
                        indexCount:4
                         indexType:MTLIndexTypeUInt16
                       indexBuffer:indexBuffer
                 indexBufferOffset:0];
}

- (void)drawTexture:(id<MTLTexture>)texture rect:(MetalRect)rect encoder:(id<MTLRenderCommandEncoder>)encoder {
    // Implement texture drawing (similar to rect drawing but with texture binding)
    // This would be implemented similar to drawRect but with texture coordinates
}

- (void)queueRectToDraw:(MetalRect)rect color:(Color)color {
    [_rectanglesToDraw addObject:@{
        @"rect": [NSValue valueWithBytes:&rect objCType:@encode(MetalRect)],
        @"color": [NSValue valueWithBytes:&color objCType:@encode(Color)]
    }];
}

- (void)queueTextureToDraw:(id<MTLTexture>)texture rect:(MetalRect)rect {
    [_texturesToDraw addObject:@{
        @"texture": texture,
        @"rect": [NSValue valueWithBytes:&rect objCType:@encode(MetalRect)]
    }];
}

@end

// Structure definitions for C interface
struct MetalContext {
    GameWindow *window;
    MTKView *view;
    MetalViewDelegate *delegate;
    KeyHandler *keyHandler;
    BOOL shouldClose;
    float width;
    float height;
};

struct Texture {
    id<MTLTexture> metalTexture;
    int width;
    int height;
};

// We'll use the compiled shader library instead of source code

// Helper to create a Metal shader library from compiled file
static id<MTLLibrary> createShaderLibrary(id<MTLDevice> device) {
    NSError *error = nil;
    NSString *libraryPath = [[NSBundle mainBundle] pathForResource:@"Shaders" ofType:@"metallib"];
    if (!libraryPath) {
        // Try current directory
        libraryPath = @"./Shaders.metallib";
    }
    
    NSURL *libraryURL = [NSURL fileURLWithPath:libraryPath];
    id<MTLLibrary> library = [device newLibraryWithURL:libraryURL error:&error];
    if (!library) {
        NSLog(@"Error loading shader library from %@: %@", libraryPath, error);
        // Fallback to default library
        library = [device newDefaultLibrary];
    }
    return library;
}

// C interface implementation
MetalContext* metal_init(const char* window_title, int width, int height) {
    @autoreleasepool {
        // Initialize AppKit
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        
        // Get device
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (!device) {
            NSLog(@"Metal is not supported on this device");
            return NULL;
        }
        
        // Create Metal context
        MetalContext *context = (MetalContext *)malloc(sizeof(MetalContext));
        context->width = width;
        context->height = height;
        context->shouldClose = NO;
        
        // Create key handler
        context->keyHandler = [[KeyHandler alloc] init];
        
        // Create window
        NSRect frame = NSMakeRect(0, 0, width, height);
        NSUInteger styleMask = NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable;
        context->window = [[GameWindow alloc] initWithContentRect:frame
                                                   styleMask:styleMask
                                                     backing:NSBackingStoreBuffered
                                                       defer:NO];
        context->window.keyHandler = context->keyHandler;
        context->window.title = [NSString stringWithUTF8String:window_title];
        [context->window center];
        [context->window makeKeyAndOrderFront:nil];
        
        // Create Metal view
        context->view = [[MTKView alloc] initWithFrame:frame device:device];
        context->view.clearColor = MTLClearColorMake(0.0, 0.0, 0.0, 1.0);
        context->view.colorPixelFormat = MTLPixelFormatBGRA8Unorm;
        context->window.contentView = context->view;
        
        // Create view delegate
        context->delegate = [[MetalViewDelegate alloc] initWithMetalDevice:device];
        context->view.delegate = context->delegate;
        
        // Setup window close notification
        [[NSNotificationCenter defaultCenter] addObserverForName:NSWindowWillCloseNotification
                                                          object:context->window
                                                           queue:nil
                                                      usingBlock:^(NSNotification *notification) {
            context->shouldClose = YES;
        }];
        
        // Activate the application
        [NSApp activateIgnoringOtherApps:YES];
        
        return context;
    }
}

void metal_cleanup(MetalContext* context) {
    if (context) {
        free(context);
    }
}

void metal_begin_frame(MetalContext* context) {
    if (context) {
        [context->delegate clearQueuedDrawCommands];
    }
}

void metal_end_frame(MetalContext* context) {
    if (context) {
        [context->view draw];
    }
}

void metal_clear(MetalContext* context, Color color) {
    if (context) {
        context->view.clearColor = MTLClearColorMake(color.r, color.g, color.b, color.a);
    }
}

void metal_draw_rect(MetalContext* context, MetalRect rect, Color color) {
    if (context) {
        [context->delegate queueRectToDraw:rect color:color];
    }
}

Texture* metal_load_texture(MetalContext* context, const char* filename) {
    // Implement texture loading from file
    // This would use NSImage or CoreGraphics to load the image, then create a Metal texture
    return NULL; // Placeholder
}

void metal_draw_texture(MetalContext* context, Texture* texture, MetalRect dest_rect) {
    if (context && texture) {
        [context->delegate queueTextureToDraw:texture->metalTexture rect:dest_rect];
    }
}

void metal_free_texture(Texture* texture) {
    if (texture) {
        free(texture);
    }
}

void metal_draw_text(MetalContext* context, const char* text, float x, float y, float size, Color color) {
    // Implement text rendering
    // This would typically use CoreText to generate a texture with the rendered text
}

bool metal_should_close(MetalContext* context) {
    if (context) {
        return context->shouldClose;
    }
    return true;
}

void metal_process_events(MetalContext* context) {
    if (context) {
        @autoreleasepool {
            NSEvent *event;
            do {
                event = [NSApp nextEventMatchingMask:NSEventMaskAny
                                          untilDate:[NSDate distantPast]
                                             inMode:NSDefaultRunLoopMode
                                            dequeue:YES];
                if (event) {
                    [NSApp sendEvent:event];
                }
            } while (event);
        }
    }
}

bool metal_is_key_pressed(MetalContext* context, int key_code) {
    if (context) {
        return [context->keyHandler isKeyPressed:key_code];
    }
    return false;
}