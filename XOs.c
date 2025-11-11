#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "AI.h"

// symbolic name for size of board etc
#define SIZE 3
#define TURN 9

// global grid for positioning x and o
char grid[SIZE][SIZE] = {
    {'1', '2', '3'},

    {'4', '5', '6'},

    {'7', '8', '9'}};

// Function declarations
void DisplayBoard();
char DecideFirstPlayer();
void PlaceXorO(char);
int checkWinner(char grid[SIZE][SIZE]);
Difficulty SelectDifficulty();
void DisplayMenu();

//------------------MAIN------------------

int main()
{
    srand(time(NULL));
    char CurrentMove;
    int isWinner = 0;

    Difficulty difficulty;

    DisplayMenu();
    difficulty = SelectDifficulty();

    CurrentMove = DecideFirstPlayer();
    printf("\nPlayer '%c' will go first!\n", CurrentMove);
    DisplayBoard();

    for (int i = 0; i < TURN; i++)
    {
        if (CurrentMove == 'X')
        {
            PlaceXorO(CurrentMove); // Human move
        }
        else
        {
            PlaceAI(CurrentMove, grid, difficulty); // AI move
        }

        isWinner = checkWinner(grid); // Pass the entire grid

        DisplayBoard();

        if (isWinner == 1)
        {
            printf("\nPlayer '%c' won!\n", CurrentMove);
            break; // End the game if there is a winner
        }

        // Switch the current player after each turn
        if (CurrentMove == 'X')
        {
            CurrentMove = 'O';
        }
        else
        {
            CurrentMove = 'X';
        }
    }

    if (isWinner == 0)
    {
        printf("\nIt's a draw!\n");
    }

    printf("\n");

    return 0;
} 

// ------------------END MAIN------------------



// difficulty menu

void DisplayMenu()
{
    printf("\n======================================\n");
    printf("    WELCOME TO TIC-TAC-TOE GAME!\n");
    printf("======================================\n");
    printf("\nSelect Difficulty Level:\n");
    printf("  1. Easy   - Random moves (beatable)\n");
    printf("  2. Medium - Mix of random and smart moves\n");
    printf("  3. Hard   - Unbeatable AI (Minimax)\n");
    printf("======================================\n");
}

Difficulty SelectDifficulty()
{
    int choice;
    
    while (1)
    {
        printf("\nEnter your choice (1-3): ");
        
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number between 1 and 3.\n");
            while (getchar() != '\n'); 
            continue;
        }
        
        switch(choice)
        {
            case 1:
                printf("\n>>> Easy mode selected! Good luck!\n");
                return EASY;
            case 2:
                printf("\n>>> Medium mode selected! This will be challenging!\n");
                return MEDIUM;
            case 3:
                printf("\n>>> Hard mode selected! Can you beat the unbeatable?\n");
                return HARD;
            default:
                printf("Invalid choice! Please enter 1, 2, or 3.\n");
        }
    }
}


// display board fucntion
void DisplayBoard()
{

    printf("\n");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf(" %c ", grid[i][j]);
            if (j < SIZE - 1)
            {
                printf("|");
            }
        }

        printf("\n");
        if (i < SIZE - 1)
        {
            printf("---+---+---\n");
        }
    }
}

// First player decider
char DecideFirstPlayer()
{
    int randomNum = rand() % 2;

    if (randomNum == 0)
    {
        return 'X';
    }
    else
    {
        return 'O';
    }
}

void PlaceXorO(char player)
{
    int choice;
    int row, col;
    int valid = 0;

    while (valid != 1)
    {
        printf("\nPlayer '%c', enter a number (1-9) to place your symbol: ", player);

        // Check if the input is an integer so program won't go in infinite loop
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a valid number between 1 and 9.\n");

            // Clear the input buffer
            while (getchar() != '\n'); // clean buffer
            continue;
        }

        if (choice < 1 || choice > 9)
        {
            printf("Invalid input! Please choose a number between 1 and 9.\n");
            continue;
        }

        row = (choice - 1) / SIZE;
        col = (choice - 1) % SIZE;

        if (grid[row][col] != 'X' && grid[row][col] != 'O')
        {
            grid[row][col] = player;
            valid = 1;
        }
        else
        {
            printf("This spot is taken. Try anotehr position!\n");
        }
    }
}

int checkWinner(char Grid[SIZE][SIZE])
{
    // Check rows
    for (int row = 0; row < SIZE; row++)
    {
        if (Grid[row][0] == Grid[row][1] && Grid[row][1] == Grid[row][2])
        {
            return 1; // Winner found in row
        }
    }

    // Check columns
    for (int col = 0; col < SIZE; col++)
    {
        if (Grid[0][col] == Grid[1][col] && Grid[1][col] == Grid[2][col])
        {
            return 1; // Winner found in column
        }
    }

    // Check diagonal (top-left to bottom-right)
    if (Grid[0][0] == Grid[1][1] && Grid[1][1] == Grid[2][2])
    {
        return 1; // Winner found in diagonal
    }

    // Check diagonal (top-right to bottom-left)
    if (Grid[0][2] == Grid[1][1] && Grid[1][1] == Grid[2][0])
    {
        return 1; // Winner found in diagonal
    }

    // No winner found
    return 0;
}