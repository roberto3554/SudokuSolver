/*
 * =============================================================================
 * File: box.c
 * =============================================================================
 * Description:
 *   Implementation of box‑related solving techniques: box singles,
 *   box creation, and candidate updates within a box.
 *
 * Dependencies:
 *   - sudoku.h
 *
 * Author: [Author Name]
 * Date: [Creation Date]
 *
 * Copyright (c) [Year] [Organization Name]. All rights reserved.
 * =============================================================================
 */

#include "sudoku.h"

/* ============================================================================
 * FUNCTION DEFINITIONS
 * ============================================================================ */

/**
 * Create and initialize the 9 boxes.
 */
Box ** create_boxes(void) {
    Box ** boxes;
    int i, j;

    boxes = (Box **)malloc(sizeof(Box *) * SIZE_SQUARES);

    for (i = 0; i < SIZE_SQUARES; i++) {
        boxes[i] = (Box *)malloc(sizeof(Box));
        boxes[i]->squares = (Square **)malloc(sizeof(Square *) * SIZE_SQUARES);
        boxes[i]->numbers = 0;
        boxes[i]->solvable = SIZE_SQUARES;

        for (j = 0; j < SIZE_SQUARES; j++) {
            boxes[i]->possible[j] = 0;
        }
    }

    return boxes;
}

/**
 * Update candidates within a box after placing a number.
 */
int update_boxes(Square *** sudoku, int row, int column) {
    int i;
    int number = sudoku[row][column]->number;
    Box * box = sudoku[row][column]->box;

    for (i = 0; i < SIZE_SQUARES; i++) {
        if (box->squares[i] == sudoku[row][column]) continue;
        if (box->squares[i]->number != 0) continue;
        if (box->squares[i]->possible[number - 1] == 0) {
            box->squares[i]->solvable--;
            box->squares[i]->possible[number - 1] = 1;
        }
    }

    return 0;
}

/**
 * Apply the "box singles" technique.
 */
int box_singles(Square *** sudoku, Box ** boxes) {
    int i, j, k;
    int count;
    int temp_number;

    for (i = 0; i < SIZE_SQUARES; i++) {
        for (j = 0; j < SIZE_SQUARES; j++) {
            count = 0;
            for (k = 0; k < SIZE_SQUARES; k++) {
                if (boxes[i]->squares[k]->number != 0) {
                    continue;
                }
                if (boxes[i]->squares[k]->possible[j] == 0) {
                    count++;
                    temp_number = k;
                }
                if (count > 1) {
                    break;
                }
            }
            if (count == 1) {
                boxes[i]->squares[temp_number]->number = j + 1;
                boxes[i]->squares[temp_number]->solvable = 0;
                update_sudoku(sudoku,
                              boxes[i]->squares[temp_number]->row,
                              boxes[i]->squares[temp_number]->column);
                update_boxes(sudoku,
                             boxes[i]->squares[temp_number]->row,
                             boxes[i]->squares[temp_number]->column);
                unsolved--;
                return 1;
            }
        }
    }

    return 0;
}