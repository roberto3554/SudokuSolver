/*
 * =============================================================================
 * File: main.c
 * =============================================================================
 * Description:
 *   Command‑line interface for the Sudoku solver. Supports full solving,
 *   single‑step mode, candidate display, and loading puzzles from file
 *   or command‑line arguments.
 *
 * Dependencies:
 *   - sudoku.h
 *   - getopt.h (for option parsing)
 *   - string.h, ctype.h
 *
 * Author: [Author Name]
 * Date: [Creation Date]
 *
 * Copyright (c) [Year] [Organization Name]. All rights reserved.
 * =============================================================================
 */

#include "sudoku.h"
#include <getopt.h>
#include <string.h>
#include <ctype.h>

/* ============================================================================
 * STATIC CONSTANTS
 * ============================================================================ */

/* Default puzzle (same as used in the original code) */
static int default_puzzle[9][9] = {
    {0,1,9, 0,0,2, 0,0,0},
    {4,7,0, 6,9,0, 0,0,1},
    {0,0,0, 4,0,0, 0,9,0},

    {8,9,4, 5,0,7, 0,0,0},
    {0,0,0, 0,0,0, 0,0,0},
    {0,0,0, 2,0,1, 9,5,8},

    {0,5,0, 0,0,6, 0,0,0},
    {6,0,0, 0,2,8, 0,7,9},
    {0,0,0, 1,0,0, 8,6,0}
};

/* ============================================================================
 * STATIC FUNCTION DECLARATIONS
 * ============================================================================ */

static void print_usage(const char * progname);
static int parse_digit(const char * s);

/* ============================================================================
 * STATIC FUNCTION DEFINITIONS
 * ============================================================================ */

/**
 * Print usage information to stdout.
 *   progname: Name of the executable.
 */
static void print_usage(const char * progname) {
    printf("Usage: %s [options]\n", progname);
    printf("Options:\n");
    printf("  -s, --step          Perform only one solving step and display the board\n");
    printf("  -p, --possibles     Show possible candidate numbers for empty cells\n");
    printf("  -f, --file FILE     Read puzzle from FILE (9 lines of 9 digits, 0 for empty)\n");
    printf("  -h, --help          Show this help message\n");
    printf("\nIf no options are given, the program solves the entire default puzzle.\n");
    printf("You can also pass exactly 81 digits as arguments (row-major order) to set the puzzle.\n");
}

/**
 * Try to parse a single digit from a string (skips non-digit characters).
 *   s: Input string.
 *   returns: The digit (0-9) or -1 if no digit found.
 */
static int parse_digit(const char * s) {
    while (*s && !isdigit(*s)) s++;
    if (*s) return *s - '0';
    return -1;
}

/* ============================================================================
 * MAIN ENTRY POINT
 * ============================================================================ */

int main(int argc, char ** argv) {
    int ** puzzle = NULL;
    int step_mode = 0;
    int show_possibles = 0;
    char * filename = NULL;
    int opt;

    /* Long options structure for getopt_long */
    static struct option long_options[] = {
        {"step",       no_argument,       0, 's'},
        {"possibles",  no_argument,       0, 'p'},
        {"file",       required_argument, 0, 'f'},
        {"help",       no_argument,       0, 'h'},
        {0, 0, 0, 0}
    };

    /* Parse command line options */
    while ((opt = getopt_long(argc, argv, "spf:h", long_options, NULL)) != -1) {
        switch (opt) {
            case 's':
                step_mode = 1;
                break;
            case 'p':
                show_possibles = 1;
                break;
            case 'f':
                filename = optarg;
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }

    /* ----------------------------------------------------------------------
     * Load puzzle from file, command‑line digits, or use default.
     * ---------------------------------------------------------------------- */
    if (filename) {
        puzzle = read_puzzle_from_file(filename);
        if (!puzzle) {
            fprintf(stderr, "Error: could not read puzzle from '%s'\n", filename);
            return 1;
        }
    } else if (optind < argc) {
        /* Treat remaining arguments as individual digits (one per argument) */
        int count = 0;
        int expected = SIZE_ROWS * SIZE_COLUMNS;
        puzzle = (int **)malloc(sizeof(int *) * SIZE_ROWS);
        for (int i = 0; i < SIZE_ROWS; i++) {
            puzzle[i] = (int *)malloc(sizeof(int) * SIZE_COLUMNS);
            for (int j = 0; j < SIZE_COLUMNS; j++) {
                int val = -1;
                if (optind < argc) {
                    val = parse_digit(argv[optind]);
                    if (val != -1) {
                        optind++;   /* consume one argument per digit */
                    }
                }
                if (val == -1) {
                    fprintf(stderr, "Error: not enough digits provided (need 81)\n");
                    return 1;
                }
                puzzle[i][j] = val;
                count++;
            }
        }
        if (count != expected) {
            fprintf(stderr, "Error: expected %d digits, got %d\n", expected, count);
            return 1;
        }
    } else {
        /* No input specified: use default puzzle */
        puzzle = create_puzzle(default_puzzle);
    }

    /* ----------------------------------------------------------------------
     * Setup and solve
     * ---------------------------------------------------------------------- */
    Sudoku * sudoku = setup_puzzle(puzzle);

    printf("Initial puzzle:\n");
    print_puzzle(sudoku->squares);
    if (show_possibles) {
        printf("\nInitial candidates:\n");
        print_possibles(sudoku->squares);
    }
    printf("\n");

    int progress;

    if (step_mode) {
        /* Single step */
        progress = check_puzzle(sudoku->squares, sudoku->boxes);
        printf("After one step (progress = %d):\n", progress);
        print_puzzle(sudoku->squares);
        if (show_possibles) {
            printf("\nCandidates after step:\n");
            print_possibles(sudoku->squares);
        }
        if (unsolved == 0) {
            printf("\nPuzzle fully solved!\n");
        } else if (!progress) {
            printf("\nNo progress made in this step.\n");
        }
    } else {
        /* Full solving loop */
        while (unsolved > 0) {
            progress = check_puzzle(sudoku->squares, sudoku->boxes);
            if (progress == 0) {
                printf("Failed to solve the puzzle.\n");
                break;
            }
        }
        printf("\nSolved puzzle:\n");
        print_puzzle(sudoku->squares);
        if (show_possibles) {
            printf("\nFinal candidates (should be empty for solved cells):\n");
            print_possibles(sudoku->squares);
        }
        if (unsolved == 0) {
            printf("\nPuzzle successfully solved!\n");
        } else {
            printf("\nPuzzle could not be completely solved.\n");
        }
    }

    return 0;
}