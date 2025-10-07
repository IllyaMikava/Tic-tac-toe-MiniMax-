# -------------------------------------
# Tic-Tac-Toe Project Makefile
# Author: Illya Mikava
# Description: Builds and runs a C Tic-Tac-Toe game with AI for any OS
# -------------------------------------

CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11

SRC     := XOs.c AI.c
TARGET  := tictactoe

# Detect OS (Windows or Unix)
OS := $(shell uname 2>/dev/null || echo Windows)

all: build run

build:
	@echo "🔧 Compiling project..."
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
	@echo "✅ Build complete!"

run:
ifeq ($(OS),Windows)
	@echo "▶ Running on Windows..."
	@./$(TARGET).exe
else
	@echo "▶ Running on Unix/Linux..."
	@./$(TARGET)
endif

clean:
	@echo "🧹 Cleaning up..."
ifeq ($(OS),Windows)
	del /Q $(TARGET).exe 2>nul || true
else
	rm -f $(TARGET)
endif
	@echo "✅ Cleanup complete!"
