#ifndef SUDOKU_H
#define SUDOKU_H

#include <stdio.h>
#include <stdlib.h>

extern int UNSOLVED;
extern int SIZE_ROWS;
extern int SIZE_COLUMNS;
extern int SIZE_SQUARES;

typedef struct Sudoku {
    struct Square *** squares;
    struct Box ** boxes;
} Sudoku;

typedef struct Box {
    struct Square ** squares;
    int numbers;
    int possible[9];
    int solvable;
    struct Box * next;
} Box;

/* Structure to represent a square in the Sudoku puzzle */
typedef struct Square {
    int number;
    int possible[9];
    int solvable;
    Box * box;
    int row;
    int column;
} Square;

/* Function prototypes for the Sudoku puzzle functions */
Sudoku * setUpPuzzle(int ** puzzle);
int updateSudoku(Square *** sudoku, int row, int column);
int ** createPuzzle(int array[9][9]);
void printPuzzle(Square *** puzzle);
int checkPuzzle(Square *** sudoku, Box ** boxes);

Sudoku * createSudoku(Square *** squares, Box ** boxes);

/* Function prototype for solving a square in the Sudoku puzzle */
int solveSquare(Square * square);

/* Function prototype for creating boxes in the Sudoku puzzle */
Box ** createBoxes();
int updateBoxes(Square *** sudoku, int row, int column);
int boxSingles(Square *** sudoku, Box ** boxes);

/* Function prototype for checking rows in the Sudoku puzzle */
int checkRows(Square *** sudoku);

#endif // SUDOKU_H