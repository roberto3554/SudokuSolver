/*
 * =============================================================================
 * File: sudoku.h
 * =============================================================================
 * Description:
 *   Main header file for the Sudoku solver library. Defines core data
 *   structures and public functions for initializing, solving, and
 *   interacting with a Sudoku puzzle.
 *
 * Dependencies:
 *   - Standard C libraries: stdio.h, stdlib.h
 *   - Used by: All source files in the project, Python interface.
 *
 * Author: [Author Name]
 * Date: [Creation Date]
 *
 * Copyright (c) [Year] [Organization Name]. All rights reserved.
 * =============================================================================
 */

#ifndef SUDOKU_H
#define SUDOKU_H

#include <stdio.h>
#include <stdlib.h>

/* ============================================================================
 * GLOBAL VARIABLES
 * ============================================================================ */

extern int unsolved;               /* Number of unsolved cells */
extern const int SIZE_ROWS;        /* Number of rows (9) */
extern const int SIZE_COLUMNS;     /* Number of columns (9) */
extern const int SIZE_SQUARES;     /* Number of 3x3 boxes (9) */

/* ============================================================================
 * TYPE DEFINITIONS
 * ============================================================================ */

/**
 * Sudoku - Container for the entire puzzle.
 *   squares: 2D array of Square pointers (9x9)
 *   boxes:   Array of Box pointers (9 boxes)
 */
typedef struct Sudoku {
    struct Square *** squares;
    struct Box ** boxes;
} Sudoku;

/**
 * Box - Represents a 3x3 subgrid.
 *   squares:  Array of Square pointers (9 cells)
 *   numbers:  Number of cells already filled in this box
 *   possible: Candidate elimination flags (0 = still possible, 1 = eliminated)
 *   solvable: Count of possible candidates remaining for the box
 *   next:     (unused) for possible linked list extension
 */
typedef struct Box {
    struct Square ** squares;
    int numbers;
    int possible[9];
    int solvable;
    struct Box * next;
} Box;

/**
 * Square - Represents a single cell in the puzzle.
 *   number:   Current value (0 = empty)
 *   possible: Candidate elimination flags (0 = still possible, 1 = eliminated)
 *   solvable: Number of remaining candidates for this cell
 *   box:      Pointer to the Box this cell belongs to
 *   row:      Row index (0-8)
 *   column:   Column index (0-8)
 */
typedef struct Square {
    int number;
    int possible[9];
    int solvable;
    Box * box;
    int row;
    int column;
} Square;

/* ============================================================================
 * CORE FUNCTION PROTOTYPES
 * ============================================================================ */

/**
 * Setup a new puzzle from a 2D integer array.
 *   puzzle: 9x9 array with values 0-9 (0 = empty)
 *   returns: Pointer to initialized Sudoku structure.
 */
Sudoku * setup_puzzle(int ** puzzle);

/**
 * Update the possible candidates of all affected cells after a number is placed.
 *   sudoku: The entire puzzle grid.
 *   row:    Row of the placed number.
 *   column: Column of the placed number.
 *   returns: 0 on success.
 */
int update_sudoku(Square *** sudoku, int row, int column);

/**
 * Create a 2D integer array from a static 9x9 array.
 *   array: 9x9 source array.
 *   returns: Dynamically allocated 2D int array.
 */
int ** create_puzzle(int array[9][9]);

/**
 * Print the current state of the puzzle in a human‑friendly format.
 *   puzzle: 9x9 grid of Square pointers.
 */
void print_puzzle(Square *** puzzle);

/**
 * Print the candidate lists for each cell (only for empty cells).
 *   puzzle: 9x9 grid of Square pointers.
 */
void print_possibles(Square *** puzzle);

/**
 * Perform one solving step (single candidate, box singles, row singles).
 *   sudoku: The entire puzzle grid.
 *   boxes:  Array of Box pointers.
 *   returns: 1 if progress was made, 0 otherwise.
 */
int check_puzzle(Square *** sudoku, Box ** boxes);

/**
 * Create a Sudoku container from existing grid and boxes.
 *   squares: 9x9 grid of Square pointers.
 *   boxes:   Array of Box pointers.
 *   returns: Pointer to Sudoku structure.
 */
Sudoku * create_sudoku(Square *** squares, Box ** boxes);

/**
 * Attempt to solve a single cell if it has exactly one candidate.
 *   square: Pointer to the cell.
 *   returns: 1 if solved, 0 otherwise.
 */
int solve_square(Square * square);

/**
 * Create and initialize all 9 boxes.
 *   returns: Array of Box pointers.
 */
Box ** create_boxes(void);

/**
 * Update the candidates in a box after placing a number.
 *   sudoku: The entire puzzle grid.
 *   row:    Row of the placed number.
 *   column: Column of the placed number.
 *   returns: 0 on success.
 */
int update_boxes(Square *** sudoku, int row, int column);

/**
 * Apply the "box singles" technique: if a candidate appears only once
 * in a box, place it.
 *   sudoku: The entire puzzle grid.
 *   boxes:  Array of Box pointers.
 *   returns: 1 if progress was made, 0 otherwise.
 */
int box_singles(Square *** sudoku, Box ** boxes);

/**
 * Apply the "row singles" technique: if a candidate appears only once
 * in a row, place it.
 *   sudoku: The entire puzzle grid.
 *   returns: 1 if progress was made, 0 otherwise.
 */
int check_rows(Square *** sudoku);

/**
 * Read a puzzle from a text file (9 lines of 9 digits, 0 for empty).
 *   filename: Path to the file.
 *   returns: Dynamically allocated 9x9 int array, or NULL on error.
 */
int ** read_puzzle_from_file(const char * filename);

/* ============================================================================
 * PYTHON BINDING API
 * ============================================================================ */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize the solver with a 9x9 puzzle.
 *   puzzle: Row‑major 9x9 array.
 */
void sudoku_init(int puzzle[9][9]);

/**
 * Perform one solving step.
 *   returns: 1 if progress was made, 0 otherwise.
 */
int sudoku_step(void);

/**
 * Check if the puzzle is fully solved.
 *   returns: 1 if solved, 0 otherwise.
 */
int sudoku_is_solved(void);

/**
 * Retrieve the current board state.
 *   board: 9x9 array to be filled with current numbers.
 */
void sudoku_get_board(int board[9][9]);

/**
 * Get the current number of unsolved cells.
 *   returns: Number of empty cells.
 */
int sudoku_get_unsolved(void);

/**
 * Free internal resources (stub implementation).
 */
void sudoku_free(void);

/**
 * Retrieve the candidate flags for a given cell.
 *   row:   Row index (0-8).
 *   col:   Column index (0-8).
 *   candidates: Output array of 9 ints (0 = candidate still possible,
 *               1 = eliminated). If the cell is solved, all entries are 1.
 */
void sudoku_get_candidates(int row, int col, int candidates[9]);

#ifdef __cplusplus
}
#endif

#endif /* SUDOKU_H */