/*
 * =============================================================================
 * File: row.c
 * =============================================================================
 * Description:
 *   Implements the "row singles" solving technique.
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
 * Check each row for a candidate that appears only once; place it.
 */
int check_rows(Square *** sudoku) {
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
                continue;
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
                sudoku[i][place[j]]->solvable = 0;
                unsolved--;
                update_sudoku(sudoku, i, place[j]);
                update_boxes(sudoku, i, place[j]);
                return 1;
            }
        }
    }

    return 0;
}