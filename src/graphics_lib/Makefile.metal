CC = clang
OBJC = clang
CFLAGS = -Wall -g
OBJCFLAGS = -fobjc-arc -g
LDFLAGS = -framework Cocoa -framework Metal -framework MetalKit -framework QuartzCore -framework CoreText

all: metal_example

# Compile the Metal shader
Shaders.metallib: Shaders.metal
	xcrun -sdk macosx metal -c Shaders.metal -o Shaders.air
	xcrun -sdk macosx metallib Shaders.air -o Shaders.metallib

# Compile the Objective-C implementation
metal_graphics.o: metal_graphics.m metal_graphics.h Shaders.metallib
	$(OBJC) $(OBJCFLAGS) -c metal_graphics.m -o metal_graphics.o

# Compile the example program
metal_example.o: metal_example.c metal_graphics.h
	$(CC) $(CFLAGS) -c metal_example.c -o metal_example.o

# Link everything together
metal_example: metal_example.o metal_graphics.o
	$(OBJC) metal_example.o metal_graphics.o $(LDFLAGS) -o metal_example
	-cp Shaders.metallib ./ 2>/dev/null || true

# Add target to convert our flappy bird game
flappy_metal: main_metal.c bird.c pipe.c utils.c metal_graphics.o
	$(CC) $(CFLAGS) main_metal.c bird.c pipe.c utils.c metal_graphics.o $(LDFLAGS) -o flappy_metal
	cp Shaders.metallib ./

clean:
	rm -f *.o *.air *.metallib metal_example flappy_metal

.PHONY: all clean