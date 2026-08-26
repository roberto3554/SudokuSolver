# Sudoku Solver

An efficient Sudoku solver with both command-line (CLI) and graphical (GUI) interfaces written in Python with PyQt5. The core solver is implemented in C for maximum performance.

## Example

![UseExample.png](images/UseExample.png)

## Features

* Solving using **naked singles**, **box singles**, and **row singles** techniques.
* CLI with options to solve step by step, display candidates, and load puzzles from a file.
* PyQt5 GUI that allows you to:

  * Edit the board manually.
  * Solve the puzzle completely or step by step.
  * View candidates for each cell.
  * Undo changes.
  * Load a predefined example.
* Modular, documented code following software quality standards.

## Requirements

* C compiler (GCC recommended)
* GNU Make
* Python 3.6 or higher
* PyQt5 (for the GUI)

## Compilation

1. Clone the repository:

   ```bash
   git clone git@github.com:roberto3554/SudokuSolver.git
   cd SudokuSolver
   ```

2. Compile with Make:

   ```bash
   make
   ```

   This will generate:

   * `build/libsudoku.so` — shared library
   * `build/sudoku_cli` — CLI executable

## Usage

### Command Line Interface

```bash
./build/sudoku_cli [options]
```

**Options:**

* `-s, --step` — Perform a single solving step and display the board.
* `-p, --possibles` — Display the candidates for each empty cell.
* `-f, --file FILE` — Read the puzzle from a file (9 lines containing 9 digits each, with `0` representing an empty cell).
* `-h, --help` — Display the help message.

You can also pass 81 digits as arguments (in row-major order) to set the puzzle directly.

**Examples:**

```bash
# Solve the default puzzle
./build/sudoku_cli

# Solve step by step while displaying candidates
./build/sudoku_cli -s -p

# Load a puzzle from a file
./build/sudoku_cli -f my_puzzle.txt
```

### Graphical User Interface

1. Install the Python dependencies:

   ```bash
   pip install -r requirements.txt
   ```

2. Launch the GUI:

   ```bash
   python src/interfaces/sudoku_gui.py
   ```

The GUI allows you to edit the board, solve the puzzle, view candidates, and undo changes.

## Project Structure

* `include/` — Public header files.
* `src/` — C and Python source code.
* `build/` — Generated binaries (ignored by Git).
* `Makefile` — Build script.
* `README.md` — This file.
* `requirements.txt` — Python dependencies.

## License

This project is distributed under the **GNU Affero General Public License v3.0 (AGPL-3.0)**.

See the `LICENSE` file for the full license text.
