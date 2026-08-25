#include "sudoku.h"

/* Function to check the Sudoku puzzle for solvable squares and update the puzzle accordingly */
int checkRows(Square *** sudoku) {
    int i, j, k;
    int sum[SIZE_ROWS];
    int place[SIZE_ROWS];

    for (i = 0; i < SIZE_ROWS; i++) {
        for (j = 0; j < SIZE_COLUMNS; j++) {
            sum[j] = 0;
            place[j] = 0;
        }
        for (j = 0; j < SIZE_COLUMNS; j++) {
            if (sudoku[i][j]->number != 0) {
                continue; // Skip already filled squares
            }
            for (k = 0; k < SIZE_COLUMNS; k++) {
                if (sudoku[i][j]->possible[k] == 0) {
                    sum[k]++;
                    place[k] = j;
                }
            }
        }
        for (j = 0; j < SIZE_COLUMNS; j++) {
            if (sum[j] == 1) {
                sudoku[i][place[j]]->number = j + 1;
                sudoku[i][place[j]]->solvable = 0; // Mark the square as not solvable
                UNSOLVED--; // Decrease the count of unsolved squares
                updateSudoku(sudoku, i, place[j]);
                updateBoxes(sudoku, i, place[j]);
                return 1; // A square was solved, return to indicate progress
            }
        }
    }

    return 0;
}