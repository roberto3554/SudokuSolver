/*
 * =============================================================================
 * File: globals.c
 * =============================================================================
 * Description:
 *   Defines the global variables used throughout the Sudoku solver.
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

int unsolved = 81;                 /* Initially all 81 cells are empty */
const int SIZE_ROWS = 9;
const int SIZE_COLUMNS = 9;
const int SIZE_SQUARES = 9;