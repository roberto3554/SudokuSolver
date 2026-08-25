#include "sudoku.h"

int boxSingles(Square *** sudoku, Box ** boxes) {
    int i, j, k;
    int count;
    int tempNumber;

    for (i = 0; i < SIZE_SQUARES; i++) {
        for (j = 0; j < SIZE_SQUARES; j++) {
            count = 0;
            for (k = 0; k < SIZE_SQUARES; k++) {
                if (boxes[i]->squares[k]->number != 0) {
                    continue; // Skip already filled squares
                }
                if (boxes[i]->squares[k]->possible[j] == 0) {
                    count++;
                    tempNumber = k; // Store the number that can be placed
                }
                if (count > 1) {
                    break; // More than one square can take this number, skip to next number
                }
            }
            if (count == 1) {
                boxes[i]->squares[tempNumber]->number = j + 1; // Place the number in the square
                boxes[i]->squares[tempNumber]->solvable = 0; // Mark the square as not solvable
                updateSudoku(sudoku, boxes[i]->squares[tempNumber]->row, boxes[i]->squares[tempNumber]->column);
                UNSOLVED--; // Decrease the count of unsolved squares
                return 1; // A square was solved, return to indicate progress
            }
        }
    }

    return 0;
}

/* Function to create boxes in the Sudoku puzzle and initialize their properties */
Box ** createBoxes() {
    Box ** boxes;
    int i, j;

    boxes = (Box **)malloc(sizeof(Box *) * SIZE_SQUARES);

    // Allocate memory for each box in the Sudoku puzzle
    for (i = 0; i < SIZE_SQUARES; i ++) {
        boxes[i] = (Box *)malloc(sizeof(Box));
        boxes[i]->squares = (Square **)malloc(sizeof(Square *) * SIZE_SQUARES);
        boxes[i]->numbers = 0;
        boxes[i]->solvable = SIZE_SQUARES;

        // Initialize the possible values for the box
        for (j = 0; j < SIZE_SQUARES; j ++) {
            boxes[i]->possible[j] = 0; // All numbers are initially possible
        }
    }

    return boxes;
}

/* Function to update the possible values for the squares in the same box of a given square */
int updateBoxes(Square *** sudoku, int row, int column) {
    int i;
    int number = sudoku[row][column]->number;
    Box * box = sudoku[row][column]->box;

    // Update the possible values for the squares in the same box
    for (i = 0; i < SIZE_SQUARES; i ++) {
        if (box->squares[i] == sudoku[row][column]) continue;
        if (box->squares[i]->possible[number - 1] == 0) {
            box->squares[i]->solvable --;
            box->squares[i]->possible[number - 1] = 1; // Mark the number as not possible
        }
    }

    return 0;
}