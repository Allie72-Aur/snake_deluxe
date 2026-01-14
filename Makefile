# Compiler and Linker configurations
CC = clang
# Using c23 standard. Note: older clang versions may require -std=c2x
CFLAGS = -Wall -Wextra -std=c23 `sdl2-config --cflags`
LDFLAGS = `sdl2-config --libs`

# Target executable name
TARGET = snake_deluxe

# Source files
SRC = snake_deluxe.c

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

# Clean up build artifacts
clean:
	rm -f $(TARGET)
	rm -f scores.dat

# Phony targets
.PHONY: all clean
