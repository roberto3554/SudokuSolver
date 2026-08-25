#include "sudoku.h"

/* Function to set up the Sudoku puzzle by creating a 3D array of Square structures based on the input puzzle */
int solveSquare(Square * square) {
    // Check if the square is already solved
    if (square->number != 0) {
        return 1; // Already solved
    }

    // Try each possible number for the square
    for (int num = 1; num <= SIZE_ROWS; num++) {
        if (square->possible[num - 1] == 0) { // If the number is possible
            square->number = num; // Assign the number to the square
            square->solvable = 0; // Mark the square as not solvable
            UNSOLVED--; // Decrease the count of unsolved squares

            return 1; // Successfully solved the square
        }
    }

    return 0; // No possible number could solve the square
}