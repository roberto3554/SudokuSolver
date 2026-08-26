/*
 * =============================================================================
 * File: square.c
 * =============================================================================
 * Description:
 *   Implements the "naked single" solving technique for a single cell.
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
 * Solve a cell if it has exactly one candidate.
 */
int solve_square(Square * square) {
    if (square->number != 0) {
        return 1;
    }

    for (int num = 1; num <= SIZE_ROWS; num++) {
        if (square->possible[num - 1] == 0) {
            square->number = num;
            square->solvable = 0;
            unsolved--;
            return 1;
        }
    }

    return 0;
}