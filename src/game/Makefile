# Makefile for your flappy game
CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 $(shell sdl2-config --cflags)
LDFLAGS := $(shell sdl2-config --libs) -lSDL2_ttf

# Add or remove sources as needed
SRCS := main.c game.c bird.c pipe.c utils.c graphics_helper.c
OBJS := $(SRCS:.c=.o)

# Default target
flappy_bird: $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# How to build .o files from .c files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean run

clean:
	rm -f $(OBJS) flappy_bird

run: flappy_bird
	./flappy_bird


