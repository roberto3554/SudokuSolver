#include "sudoku.h"

/* Function to create a Sudoku structure with the given squares and boxes */
Sudoku * createSudoku(Square *** squares, Box ** boxes) {
    Sudoku * sudoku = (Sudoku *)malloc(sizeof(Sudoku));
    sudoku->squares = squares;
    sudoku->boxes = boxes;
    return sudoku;
}

/* Function to set up the Sudoku puzzle by creating a 3D array of Square structures based on the input puzzle */
Sudoku * setUpPuzzle(int ** puzzle) {
    Square *** sudoku;
    Box ** boxes;
    int i, j, k;

    sudoku = (Square ***)malloc(sizeof(Square **) * SIZE_ROWS);
    boxes = createBoxes();

    for (i = 0; i < SIZE_ROWS; i++) {
        sudoku[i] = (Square **)malloc(sizeof(Square *) * SIZE_COLUMNS);
        for (j = 0; j < SIZE_COLUMNS; j++) {
            sudoku[i][j] = (Square *)malloc(sizeof(Square));
            sudoku[i][j]->number = puzzle[i][j];

            for (k = 0; k < SIZE_ROWS; k++)
                sudoku[i][j]->possible[k] = 0;

            sudoku[i][j]->row = i;
            sudoku[i][j]->column = j;
            sudoku[i][j]->solvable = SIZE_SQUARES;

            // Assign to the correct box using the formula
            int boxIndex = (i / 3) * 3 + (j / 3);
            Box *box = boxes[boxIndex];
            box->squares[box->numbers] = sudoku[i][j];
            sudoku[i][j]->box = box;
            box->numbers++;
        }
    }

    // Process the given clues
    for (i = 0; i < SIZE_ROWS; i++) {
        for (j = 0; j < SIZE_COLUMNS; j++) {
            if (sudoku[i][j]->number != 0) {
                sudoku[i][j]->solvable = 0;
                updateSudoku(sudoku, i, j);
                updateBoxes(sudoku, i, j);
                UNSOLVED--;
            }
        }
    }

    return createSudoku(sudoku, boxes);
}

/* Function to update the Sudoku puzzle by marking numbers as not possible in the same row and column of a given square */
int updateSudoku(Square *** sudoku, int row, int column) {
    int i;
    int number = sudoku[row][column]->number;

    // Update row (skip current square)
    for (i = 0; i < SIZE_ROWS; i++) {
        if (i == row) continue;
        if (sudoku[i][column]->possible[number - 1] == 0) {
            sudoku[i][column]->solvable--;
        }
        sudoku[i][column]->possible[number - 1] = 1;
    }

    // Update column (skip current square)
    for (i = 0; i < SIZE_COLUMNS; i++) {
        if (i == column) continue;
        if (sudoku[row][i]->possible[number - 1] == 0) {
            sudoku[row][i]->solvable--;
        }
        sudoku[row][i]->possible[number - 1] = 1;
    }

    return 0;
}

/* Function to check the Sudoku puzzle for solvable squares and update the puzzle accordingly */
int checkPuzzle(Square *** sudoku, Box ** boxes) {
    int i, j;
    for (i = 0; i < SIZE_ROWS; i++) {
        for (j = 0; j < SIZE_COLUMNS; j++) {
            if (sudoku[i][j]->solvable == 1) {
                solveSquare(sudoku[i][j]);
                updateSudoku(sudoku, i, j);
                updateBoxes(sudoku, i, j);

                return 1; // A square was solved, return to indicate progress
            }
        }
    }

    if (boxSingles(sudoku, boxes)) { // Check for box singles if no squares were solved in the previous loop
        return 1;
    }

    return checkRows(sudoku); // Check for row singles if no squares were solved in the previous loops
}

/* Function to create a Sudoku puzzle represented as a 2D array of integers */
int ** createPuzzle(int array[9][9]) {
    int ** puzzle;
    int i, j;

    puzzle = (int**)malloc(sizeof(int *) * SIZE_ROWS);

    // Allocate memory for each row of the puzzle and copy the values from the predefined array
    for (i = 0; i < SIZE_ROWS; i ++) {
        puzzle[i] = (int*)malloc(sizeof(int) * SIZE_COLUMNS);
        for (j = 0; j < SIZE_COLUMNS; j ++) {
            puzzle[i][j] = array[i][j];
        }
    }
    
    return puzzle;
}

/* Function to print the Sudoku puzzle in a formatted manner */
void printPuzzle(Square *** puzzle) {
    int i, j;

    // Print the Sudoku puzzle with grid lines for better readability
    printf("-------------------------\n");
    for (i = 0; i < SIZE_ROWS; i ++) {
        printf("| ");
        // Print each number in the row, adding vertical separators every 3 numbers
        for (j = 0; j < SIZE_COLUMNS; j ++) {
            printf("%d ", puzzle[i][j]->number);
            if ((j+1) %3 == 0) {
                printf("| ");
            }
        }
        // Print a newline after each row and add horizontal separators every 3 rows
        printf("\n");
        if ((i+1) %3 == 0) {
            printf("-------------------------\n");
        }
    }
}