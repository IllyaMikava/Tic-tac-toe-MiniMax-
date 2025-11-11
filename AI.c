#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include "AI.h"

// Function prototypes
int isMovesLeft(char grid[SIZE][SIZE]);
int evaluate(char grid[SIZE][SIZE]);
int minimax(char grid[SIZE][SIZE], int depth, int isMax, char aiPlayer, char humanPlayer);
void PlaceAIRandom(char player, char grid[SIZE][SIZE]);
void PlaceAIMinimax(char player, char grid[SIZE][SIZE]);

// ------------------ AI Move (with difficulty) ------------------
void PlaceAI(char player, char grid[SIZE][SIZE], Difficulty difficulty) {
    switch(difficulty) {
        case EASY:
            // Easy: Random moves
            PlaceAIRandom(player, grid);
            break;
        case MEDIUM:
            // Medium: 50% random, 50% optimal
            if (rand() % 2 == 0) {
                PlaceAIRandom(player, grid);
            } else {
                PlaceAIMinimax(player, grid);
            }
            break;
        case HARD:
            // Hard: Always optimal (minimax)
            PlaceAIMinimax(player, grid);
            break;
    }
}

// ------------------ easy mode ------------------
void PlaceAIRandom(char player, char grid[SIZE][SIZE]) {
    int validMoves[9][2];
    int count = 0;
    
    // Find all valid moves
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] != 'X' && grid[i][j] != 'O') {
                validMoves[count][0] = i;
                validMoves[count][1] = j;
                count++;
            }
        }
    }
    
    // Choose a random valid move
    if (count > 0) {
        int randomIndex = rand() % count;
        int row = validMoves[randomIndex][0];
        int col = validMoves[randomIndex][1];
        grid[row][col] = player;
        printf("\nAI placed '%c' at position %d\n", player, row * SIZE + col + 1);
    }
}

// ------------------ Evaluate board ------------------
// ------------------ Hard Mode: Minimax AI ------------------
void PlaceAIMinimax(char player, char grid[SIZE][SIZE]) {
    int bestVal = INT_MIN;
    int bestRow = -1, bestCol = -1;
    char opponent = (player == 'X') ? 'O' : 'X';
    
    // Try all moves
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] != 'X' && grid[i][j] != 'O') {
                char backup = grid[i][j];
                grid[i][j] = player;
                int moveVal = minimax(grid, 0, 0, player, opponent);
                grid[i][j] = backup;
                if (moveVal > bestVal) {
                    bestRow = i;
                    bestCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    grid[bestRow][bestCol] = player;
    printf("\nAI placed '%c' at position %d\n", player, bestRow * SIZE + bestCol + 1);
}

// ------------------ Check moves left ------------------
int isMovesLeft(char grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (grid[i][j] != 'X' && grid[i][j] != 'O')
                return 1;
    return 0;
}

int evaluate(char grid[SIZE][SIZE]) {
    // Rows
    for (int row = 0; row < SIZE; row++)
        if (grid[row][0] == grid[row][1] && grid[row][1] == grid[row][2]) {
            if (grid[row][0] == 'O') return +10;
            else if (grid[row][0] == 'X') return -10;
        }
    
    // Cols
    for (int col = 0; col < SIZE; col++)
        if (grid[0][col] == grid[1][col] && grid[1][col] == grid[2][col]) {
            if (grid[0][col] == 'O') return +10;
            else if (grid[0][col] == 'X') return -10;
        }
    
    // Diagonals
    if (grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2]) {
        if (grid[0][0] == 'O') return +10;
        else if (grid[0][0] == 'X') return -10;
    }
    if (grid[0][2] == grid[1][1] && grid[1][1] == grid[2][0]) {
        if (grid[0][2] == 'O') return +10;
        else if (grid[0][2] == 'X') return -10;
    }
    return 0;
}

// ------------------ Minimax ------------------
int minimax(char grid[SIZE][SIZE], int depth, int isMax, char aiPlayer, char humanPlayer) {
    int score = evaluate(grid);
    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (!isMovesLeft(grid)) return 0;
    
    if (isMax) {
        int best = INT_MIN;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (grid[i][j] != 'X' && grid[i][j] != 'O') {
                    char backup = grid[i][j];
                    grid[i][j] = aiPlayer;
                    best = (best > minimax(grid, depth+1, 0, aiPlayer, humanPlayer)) ? best : minimax(grid, depth+1, 0, aiPlayer, humanPlayer);
                    grid[i][j] = backup;
                }
            }
        }
        return best;
    } else {
        int best = INT_MAX;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (grid[i][j] != 'X' && grid[i][j] != 'O') {
                    char backup = grid[i][j];
                    grid[i][j] = humanPlayer;
                    best = (best < minimax(grid, depth+1, 1, aiPlayer, humanPlayer)) ? best : minimax(grid, depth+1, 1, aiPlayer, humanPlayer);
                    grid[i][j] = backup;
                }
            }
        }
        return best;
    }
}
