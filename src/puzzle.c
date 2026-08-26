/*
 * =============================================================================
 * File: puzzle.c
 * =============================================================================
 * Description:
 *   Core puzzle management functions: creation, setup, updating,
 *   checking, printing, and Python binding implementation.
 *
 * Dependencies:
 *   - sudoku.h
 *   - string.h, ctype.h
 *
 * Author: [Author Name]
 * Date: [Creation Date]
 *
 * Copyright (c) [Year] [Organization Name]. All rights reserved.
 * =============================================================================
 */

#include "sudoku.h"
#include <string.h>
#include <ctype.h>

/* ============================================================================
 * STATIC DATA (internal state for Python bindings)
 * ============================================================================ */

static Sudoku * current_sudoku = NULL;
static int ** current_puzzle = NULL;

/* ============================================================================
 * FUNCTION DEFINITIONS
 * ============================================================================ */

/**
 * Create a Sudoku container from existing grid and boxes.
 */
Sudoku * create_sudoku(Square *** squares, Box ** boxes) {
    Sudoku * sudoku = (Sudoku *)malloc(sizeof(Sudoku));
    sudoku->squares = squares;
    sudoku->boxes = boxes;
    return sudoku;
}

/**
 * Set up the entire puzzle from a 2D integer array.
 */
Sudoku * setup_puzzle(int ** puzzle) {
    Square *** sudoku;
    Box ** boxes;
    int i, j, k;

    sudoku = (Square ***)malloc(sizeof(Square **) * SIZE_ROWS);
    boxes = create_boxes();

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

            int boxIndex = (i / 3) * 3 + (j / 3);
            Box *box = boxes[boxIndex];
            box->squares[box->numbers] = sudoku[i][j];
            sudoku[i][j]->box = box;
            box->numbers++;
        }
    }

    /* Initialize candidates for pre‑filled cells */
    for (i = 0; i < SIZE_ROWS; i++) {
        for (j = 0; j < SIZE_COLUMNS; j++) {
            if (sudoku[i][j]->number != 0) {
                sudoku[i][j]->solvable = 0;
                update_sudoku(sudoku, i, j);
                update_boxes(sudoku, i, j);
                unsolved--;
            }
        }
    }

    return create_sudoku(sudoku, boxes);
}

/**
 * Update candidates in the same row and column after placing a number.
 */
int update_sudoku(Square *** sudoku, int row, int column) {
    int i;
    int number = sudoku[row][column]->number;

    for (i = 0; i < SIZE_ROWS; i++) {
        if (i == row) continue;
        if (sudoku[i][column]->number != 0) continue;
        if (sudoku[i][column]->possible[number - 1] == 0) {
            sudoku[i][column]->solvable--;
        }
        sudoku[i][column]->possible[number - 1] = 1;
    }

    for (i = 0; i < SIZE_COLUMNS; i++) {
        if (i == column) continue;
        if (sudoku[row][i]->number != 0) continue;
        if (sudoku[row][i]->possible[number - 1] == 0) {
            sudoku[row][i]->solvable--;
        }
        sudoku[row][i]->possible[number - 1] = 1;
    }

    return 0;
}

/**
 * Perform one full solving iteration.
 */
int check_puzzle(Square *** sudoku, Box ** boxes) {
    int i, j;

    /* Check for cells with exactly one candidate (naked singles) */
    for (i = 0; i < SIZE_ROWS; i++) {
        for (j = 0; j < SIZE_COLUMNS; j++) {
            if (sudoku[i][j]->solvable == 1) {
                solve_square(sudoku[i][j]);
                update_sudoku(sudoku, i, j);
                update_boxes(sudoku, i, j);
                return 1;
            }
        }
    }

    /* Apply box singles */
    if (box_singles(sudoku, boxes)) {
        return 1;
    }

    /* Apply row singles */
    return check_rows(sudoku);
}

/**
 * Create a dynamically allocated 9x9 array from a static one.
 */
int ** create_puzzle(int array[9][9]) {
    int ** puzzle;
    int i, j;

    puzzle = (int **)malloc(sizeof(int *) * SIZE_ROWS);
    for (i = 0; i < SIZE_ROWS; i++) {
        puzzle[i] = (int *)malloc(sizeof(int) * SIZE_COLUMNS);
        for (j = 0; j < SIZE_COLUMNS; j++) {
            puzzle[i][j] = array[i][j];
        }
    }
    return puzzle;
}

/**
 * Print the puzzle in a formatted grid.
 */
void print_puzzle(Square *** puzzle) {
    int i, j;
    printf("-------------------------\n");
    for (i = 0; i < SIZE_ROWS; i++) {
        printf("| ");
        for (j = 0; j < SIZE_COLUMNS; j++) {
            printf("%d ", puzzle[i][j]->number);
            if ((j + 1) % 3 == 0) {
                printf("| ");
            }
        }
        printf("\n");
        if ((i + 1) % 3 == 0) {
            printf("-------------------------\n");
        }
    }
}

/**
 * Print candidate lists for each empty cell.
 */
void print_possibles(Square *** puzzle) {
    int i, j, k;
    printf("Candidate lists:\n");
    for (i = 0; i < SIZE_ROWS; i++) {
        for (j = 0; j < SIZE_COLUMNS; j++) {
            if (puzzle[i][j]->number != 0) {
                printf("  .  ");
            } else {
                printf("{");
                int first = 1;
                for (k = 0; k < SIZE_ROWS; k++) {
                    if (puzzle[i][j]->possible[k] == 0) {
                        if (!first) printf(",");
                        printf("%d", k + 1);
                        first = 0;
                    }
                }
                printf("} ");
            }
            if ((j + 1) % 3 == 0) printf(" ");
        }
        printf("\n");
        if ((i + 1) % 3 == 0) printf("\n");
    }
}

/**
 * Read a puzzle from a text file.
 */
int ** read_puzzle_from_file(const char * filename) {
    FILE * fp = fopen(filename, "r");
    if (!fp) return NULL;

    int ** puzzle = (int **)malloc(sizeof(int *) * SIZE_ROWS);
    if (!puzzle) {
        fclose(fp);
        return NULL;
    }

    int i, j;
    for (i = 0; i < SIZE_ROWS; i++) {
        puzzle[i] = (int *)malloc(sizeof(int) * SIZE_COLUMNS);
        if (!puzzle[i]) {
            for (int k = 0; k < i; k++) free(puzzle[k]);
            free(puzzle);
            fclose(fp);
            return NULL;
        }
        for (j = 0; j < SIZE_COLUMNS; j++) {
            int val;
            if (fscanf(fp, "%d", &val) != 1) {
                for (int k = 0; k <= i; k++) free(puzzle[k]);
                free(puzzle);
                fclose(fp);
                return NULL;
            }
            if (val < 0 || val > 9) {
                for (int k = 0; k <= i; k++) free(puzzle[k]);
                free(puzzle);
                fclose(fp);
                return NULL;
            }
            puzzle[i][j] = val;
        }
    }

    fclose(fp);
    return puzzle;
}

/* ============================================================================
 * PYTHON BINDING IMPLEMENTATION
 * ============================================================================ */

void sudoku_init(int puzzle[9][9]) {
    unsolved = 81;
    if (current_puzzle) {
        for (int i = 0; i < SIZE_ROWS; i++) free(current_puzzle[i]);
        free(current_puzzle);
    }
    current_puzzle = create_puzzle(puzzle);
    current_sudoku = setup_puzzle(current_puzzle);
}

int sudoku_step(void) {
    if (!current_sudoku) return 0;
    return check_puzzle(current_sudoku->squares, current_sudoku->boxes);
}

int sudoku_is_solved(void) {
    return unsolved == 0;
}

int sudoku_get_unsolved(void) {
    return unsolved;
}

void sudoku_get_board(int board[9][9]) {
    if (!current_sudoku) return;
    for (int i = 0; i < SIZE_ROWS; i++) {
        for (int j = 0; j < SIZE_COLUMNS; j++) {
            board[i][j] = current_sudoku->squares[i][j]->number;
        }
    }
}

void sudoku_free(void) {
    /* Not properly implemented for brevity */
    current_sudoku = NULL;
    current_puzzle = NULL;
}

void sudoku_get_candidates(int row, int col, int candidates[9]) {
    if (!current_sudoku) return;
    Square * sq = current_sudoku->squares[row][col];
    if (sq->number != 0) {
        for (int i = 0; i < 9; i++) candidates[i] = 1;
        return;
    }
    for (int i = 0; i < 9; i++) {
        candidates[i] = sq->possible[i];
    }
}