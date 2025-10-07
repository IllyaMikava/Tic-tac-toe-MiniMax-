# Tic Tac Toe with Minimax AI

## Description
This is a C implementation of Tic Tac Toe with an AI opponent using the **Minimax algorithm**.  
The AI can play optimally against a human player.

## Features
- Human vs AI gameplay
- AI uses Minimax to choose optimal moves
- Validates player input
- Detects winner or draw
- Cross-platform build using Makefile

## Files
- `XOs.c` : Main game logic for human input and gameplay
- `AI.c` : AI logic and Minimax implementation
- `AI.h` : Header file with function declarations and constants
- `Makefile` : Builds and runs the project on Windows and Unix/Linux

## How to Run
1. Build the project using Makefile:

```bash
make
./tictactoe   # Unix/Linux
tictactoe.exe # Windows
