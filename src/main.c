#include "sudoku.h"

int UNSOLVED = 81;
int SIZE_ROWS = 9;
int SIZE_COLUMNS = 9;
int SIZE_SQUARES = 9;

int main () {
    int array[9][9] = {
        0, 1, 9,    0, 0, 2,    0, 0, 0,
        4, 7, 0,    6, 9, 0,    0, 0, 1,
        0, 0, 0,    4, 0, 0,    0, 9, 0,

        8, 9, 4,    5, 0, 7,    0, 0, 0,
        0, 0, 0,    0, 0, 0,    0, 0, 0,
        0, 0, 0,    2, 0, 1,    9, 5, 8,

        0, 5, 0,    0, 0, 6,    0, 0, 0,
        6, 0, 0,    0, 2, 8,    0, 7, 9,
        0, 0, 0,    1, 0, 0,    8, 6, 0
    };

    int ** puzzle = createPuzzle(array);
    int progress;
    Sudoku * sudoku;

    sudoku = setUpPuzzle(puzzle);

    printf("Initial puzzle:\n");

    printPuzzle(sudoku->squares);
    
    printf("\n");

    while (UNSOLVED > 0) {
        progress = checkPuzzle(sudoku->squares, sudoku->boxes);
        if (progress == 0) {
            printf("Failed to solve the puzzle.\n");
            break;
        }
    }

    printf("\nSolved puzzle:\n");

    printPuzzle(sudoku->squares);

    return 0;
}