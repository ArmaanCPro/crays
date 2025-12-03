# Define the output executable name
TARGET = crays

# Get CFLAGS (compiler flags) and LIBS (linker flags) from pkg-config
# Use 'sdl2' which is the modern standard, rather than 'sdl2-config' directly
# On most Arch-based systems, this is the most reliable method.
SDL_CFLAGS := $(shell pkg-config --cflags sdl2)
SDL_LIBS := $(shell pkg-config --libs sdl2)

# Define the compiler and linker (standard GCC)
CC = gcc

# Define C standard flags (e.g., -std=c11 for modern C)
CFLAGS = -O3 -s -std=c23 -lm -Wall -Wextra -pedantic -Werror $(SDL_CFLAGS)

# Define Linker flags
LDFLAGS = $(SDL_LIBS)

# --- Targets ---

# Default target: builds the executable
all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET) $(LDFLAGS)

# Clean target: removes the compiled executable
clean:
	rm -f $(TARGET)

.PHONY: all clean

