# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g  # -g for debugging
LDFLAGS = -lraylib -lGL -lm -lpthread -ldl  # Linux
# LDFLAGS = -lraylib -framework OpenGL -framework Cocoa  # macOS

# Project name
TARGET = window

# Source files
SRCS = window.c

# Object files (automatically generated)
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compile .c files into .o files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)


