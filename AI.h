#ifndef AI_H
#define AI_H
#define SIZE 3

// Difficulty levels
typedef enum {
    EASY = 1,
    MEDIUM = 2,
    HARD = 3
} Difficulty;

void PlaceAI(char player, char grid[SIZE][SIZE], Difficulty difficulty);

#endif