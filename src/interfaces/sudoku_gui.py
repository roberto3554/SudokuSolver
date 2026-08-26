#!/usr/bin/env python3
# -*- coding: utf-8 -*-

"""
=============================================================================
File: sudoku_gui.py
=============================================================================
Description:
    Graphical user interface for the Sudoku solver, built with PyQt5.
    Communicates with the shared C library (libsudoku.so) to solve puzzles
    step by step or fully.

Dependencies:
    - PyQt5
    - ctypes (standard library)
    - libsudoku.so (built from C sources)

Author: [Author Name]
Date: [Creation Date]

Copyright (c) [Year] [Organization Name]. All rights reserved.
=============================================================================
"""

import sys
import os
import ctypes
from PyQt5.QtWidgets import (QApplication, QMainWindow, QWidget, QVBoxLayout,
                             QHBoxLayout, QLineEdit, QLabel, QPushButton,
                             QFrame, QMessageBox, QSizePolicy)
from PyQt5.QtCore import Qt, QRect
from PyQt5.QtGui import QFont, QIntValidator, QPainter, QPen, QColor

# ============================================================================
# LOAD THE SHARED LIBRARY
# ============================================================================

# Adjust the path if the GUI is moved to a subdirectory.
LIB_PATH = os.path.join(os.path.dirname(__file__), '..', '..', 'build', 'libsudoku.so')
if not os.path.exists(LIB_PATH):
    LIB_PATH = os.path.join(os.path.dirname(__file__), 'libsudoku.so')
    if not os.path.exists(LIB_PATH):
        LIB_PATH = './libsudoku.so'
        if not os.path.exists(LIB_PATH):
            QMessageBox.critical(None, "Error", "libsudoku.so not found")
            sys.exit(1)

lib = ctypes.CDLL(LIB_PATH)

lib.sudoku_init.argtypes = [ctypes.POINTER(ctypes.c_int * 9)]
lib.sudoku_init.restype = None

lib.sudoku_step.argtypes = []
lib.sudoku_step.restype = ctypes.c_int

lib.sudoku_is_solved.argtypes = []
lib.sudoku_is_solved.restype = ctypes.c_int

lib.sudoku_get_board.argtypes = [ctypes.POINTER(ctypes.c_int * 9)]
lib.sudoku_get_board.restype = None

lib.sudoku_get_unsolved.argtypes = []
lib.sudoku_get_unsolved.restype = ctypes.c_int

lib.sudoku_get_candidates.argtypes = [ctypes.c_int, ctypes.c_int,
                                      ctypes.POINTER(ctypes.c_int * 9)]
lib.sudoku_get_candidates.restype = None

# ============================================================================
# HELPER FUNCTIONS
# ============================================================================

def list_to_c_array(matrix):
    """Convert a 9x9 Python list to a C array of ints."""
    Array9 = ctypes.c_int * 9
    CArray2D = Array9 * 9
    c_arr = CArray2D()
    for i in range(9):
        for j in range(9):
            c_arr[i][j] = matrix[i][j]
    return c_arr

# ============================================================================
# CUSTOM GRID WIDGET
# ============================================================================

class SudokuGrid(QWidget):
    """Widget that displays the Sudoku grid, cells, and candidate notes."""

    def __init__(self, parent=None):
        super().__init__(parent)
        self.setMinimumSize(400, 400)
        self.setSizePolicy(QSizePolicy.Expanding, QSizePolicy.Expanding)

        self.cells = [[None for _ in range(9)] for _ in range(9)]
        self.candidates_labels = [[None for _ in range(9)] for _ in range(9)]
        self.show_candidates = False

        # Fonts
        self.font_main = QFont("Segoe UI", 18, QFont.Bold)
        self.font_candidates = QFont("Courier", 8)

        # Create cell widgets
        for r in range(9):
            for c in range(9):
                cell = QLineEdit(self)
                cell.setMaxLength(1)
                cell.setAlignment(Qt.AlignCenter)
                cell.setFont(self.font_main)
                cell.setValidator(QIntValidator(1, 9, self))
                cell.setStyleSheet("""
                    QLineEdit {
                        background: transparent;
                        border: none;
                        color: #0d47a1;
                    }
                """)
                cell.textChanged.connect(
                    lambda text, row=r, col=c: self.on_cell_changed(text, row, col)
                )
                self.cells[r][c] = cell

                label = QLabel(self)
                label.setAlignment(Qt.AlignCenter)
                label.setFont(self.font_candidates)
                label.setStyleSheet("color: #666; background: transparent;")
                label.setAttribute(Qt.WA_TransparentForMouseEvents)
                label.hide()
                self.candidates_labels[r][c] = label

        self.cell_size = 50  # will be recalculated in resizeEvent

    def on_cell_changed(self, text, row, col):
        """Handle user input in a cell."""
        main_window = self.parent()
        while main_window and not isinstance(main_window, SudokuGUI):
            main_window = main_window.parent()
        if main_window:
            if text and text.isdigit():
                val = int(text)
                main_window.clues[row][col] = True
                self.cells[row][col].setStyleSheet("""
                    QLineEdit {
                        background: transparent;
                        border: none;
                        color: #0d47a1;
                        font-weight: bold;
                    }
                """)
                self.cells[row][col].setReadOnly(False)
            else:
                main_window.clues[row][col] = False
                self.cells[row][col].setStyleSheet("""
                    QLineEdit {
                        background: transparent;
                        border: none;
                        color: #0d47a1;
                    }
                """)
                self.cells[row][col].setReadOnly(False)

            board = self.get_board()
            main_window.init_solver(board)

        if self.show_candidates:
            self.update_candidates_display()

    def set_show_candidates(self, show):
        """Show or hide candidate labels."""
        self.show_candidates = show
        if show:
            self.update_candidates_display()
        else:
            for r in range(9):
                for c in range(9):
                    self.candidates_labels[r][c].hide()

    def update_candidates_display(self):
        """Refresh the candidate notes for all cells."""
        if not self.show_candidates:
            return
        board = self.get_board()
        for r in range(9):
            for c in range(9):
                label = self.candidates_labels[r][c]
                if board[r][c] != 0:
                    label.hide()
                    continue
                candidates_array = (ctypes.c_int * 9)()
                lib.sudoku_get_candidates(r, c, candidates_array)
                possibles = [i+1 for i in range(9) if candidates_array[i] == 0]
                if possibles:
                    lines = []
                    for row in range(3):
                        line = ""
                        for col in range(3):
                            num = row*3 + col + 1
                            if num in possibles:
                                line += str(num)
                            else:
                                line += " "
                        lines.append(line)
                    label.setText("\n".join(lines))
                    label.show()
                else:
                    label.hide()

    def set_board(self, board, clues=None):
        """Set the board values and apply styling based on clues."""
        for r in range(9):
            for c in range(9):
                val = board[r][c]
                if val != 0:
                    self.cells[r][c].setText(str(val))
                else:
                    self.cells[r][c].setText("")
        self.update_styles(clues)
        if self.show_candidates:
            self.update_candidates_display()

    def update_styles(self, clues=None):
        """Apply colors: blue for clues, black for solver-generated numbers."""
        for r in range(9):
            for c in range(9):
                cell = self.cells[r][c]
                val = int(cell.text()) if cell.text() and cell.text().isdigit() else 0
                if val == 0:
                    cell.setStyleSheet("""
                        QLineEdit {
                            background: transparent;
                            border: none;
                            color: #0d47a1;
                        }
                    """)
                    cell.setReadOnly(False)
                else:
                    if clues is not None and clues[r][c]:
                        cell.setStyleSheet("""
                            QLineEdit {
                                background: transparent;
                                border: none;
                                color: #0d47a1;
                                font-weight: bold;
                            }
                        """)
                        cell.setReadOnly(False)
                    else:
                        cell.setStyleSheet("""
                            QLineEdit {
                                background: transparent;
                                border: none;
                                color: #000000;
                                font-weight: normal;
                            }
                        """)
                        cell.setReadOnly(True)

    def get_board(self):
        """Retrieve the current board as a 9x9 list of ints."""
        board = [[0]*9 for _ in range(9)]
        for r in range(9):
            for c in range(9):
                text = self.cells[r][c].text()
                if text and text.isdigit():
                    board[r][c] = int(text)
        return board

    def clear_all(self):
        """Clear all cells and reset styles."""
        for r in range(9):
            for c in range(9):
                self.cells[r][c].setText("")
                self.cells[r][c].setStyleSheet("""
                    QLineEdit {
                        background: transparent;
                        border: none;
                        color: #0d47a1;
                    }
                """)
                self.cells[r][c].setReadOnly(False)
        if self.show_candidates:
            self.update_candidates_display()

    def resizeEvent(self, event):
        """Layout the cell widgets according to the widget size."""
        w = self.width()
        h = self.height()
        size = min(w, h)
        dx = (w - size) // 2
        dy = (h - size) // 2
        self.cell_size = size // 9

        for r in range(9):
            for c in range(9):
                x = dx + c * self.cell_size
                y = dy + r * self.cell_size
                self.cells[r][c].setGeometry(x, y, self.cell_size, self.cell_size)

                margin = 2
                label_x = x + margin
                label_y = y + margin
                label_w = self.cell_size - 2*margin
                label_h = self.cell_size - 2*margin
                self.candidates_labels[r][c].setGeometry(label_x, label_y,
                                                         label_w, label_h)
                font_size = max(4, int(self.cell_size / 7))
                self.candidates_labels[r][c].setFont(QFont("Courier", font_size))

        super().resizeEvent(event)

    def paintEvent(self, event):
        """Draw grid lines and borders."""
        painter = QPainter(self)
        painter.fillRect(self.rect(), Qt.white)

        w = self.width()
        h = self.height()
        size = min(w, h)
        dx = (w - size) // 2
        dy = (h - size) // 2
        cell = self.cell_size

        pen_fine = QPen(QColor(100, 100, 100), 1)
        pen_thick = QPen(Qt.black, 3)
        pen_border = QPen(Qt.black, 4)

        for i in range(1, 9):
            x = dx + i * cell
            painter.setPen(pen_thick if i % 3 == 0 else pen_fine)
            painter.drawLine(x, dy, x, dy + size)

        for i in range(1, 9):
            y = dy + i * cell
            painter.setPen(pen_thick if i % 3 == 0 else pen_fine)
            painter.drawLine(dx, y, dx + size, y)

        painter.setPen(pen_border)
        painter.drawRect(dx, dy, size, size)

        super().paintEvent(event)


# ============================================================================
# MAIN WINDOW
# ============================================================================

class SudokuGUI(QMainWindow):
    """Main application window."""

    def __init__(self):
        super().__init__()
        self.setWindowTitle("Sudoku Solver")
        self.setMinimumSize(600, 700)
        self.setStyleSheet(self.get_stylesheet())

        central = QWidget()
        self.setCentralWidget(central)
        main_layout = QVBoxLayout(central)
        main_layout.setSpacing(20)

        self.grid = SudokuGrid(self)
        main_layout.addWidget(self.grid, stretch=1)

        # Buttons
        btn_layout = QHBoxLayout()
        self.btn_solve_all = QPushButton("Solve All")
        self.btn_step = QPushButton("Step")
        self.btn_undo = QPushButton("Undo")
        self.btn_clear = QPushButton("Clear")
        self.btn_candidates = QPushButton("Show Candidates")
        self.btn_load_default = QPushButton("Load Example")
        self.btn_candidates.setCheckable(True)

        for btn in (self.btn_solve_all, self.btn_step, self.btn_undo,
                    self.btn_clear, self.btn_candidates, self.btn_load_default):
            btn_layout.addWidget(btn)

        main_layout.addLayout(btn_layout)

        self.status_label = QLabel("Ready")
        self.status_label.setAlignment(Qt.AlignCenter)
        self.status_label.setFont(QFont("Segoe UI", 10))
        main_layout.addWidget(self.status_label)

        # Connections
        self.btn_solve_all.clicked.connect(self.solve_all)
        self.btn_step.clicked.connect(self.step)
        self.btn_undo.clicked.connect(self.undo)
        self.btn_clear.clicked.connect(self.clear_board)
        self.btn_candidates.toggled.connect(self.toggle_candidates)
        self.btn_load_default.clicked.connect(self.load_default)

        # State
        self.history = []           # list of (board, clues)
        self.clues = [[False]*9 for _ in range(9)]
        self.clear_board()

    def get_stylesheet(self):
        """Return the stylesheet for the application."""
        return """
        QMainWindow { background-color: #f0f0f0; }
        QPushButton {
            background-color: #5b9bd5;
            color: white;
            border: none;
            border-radius: 4px;
            padding: 8px 16px;
            font-weight: bold;
            font-size: 12px;
        }
        QPushButton:hover { background-color: #4a8bc2; }
        QPushButton:pressed { background-color: #3a7aa8; }
        QPushButton:checked { background-color: #ffb74d; }
        QLabel { color: #333; }
        """

    def load_default(self):
        """Load the default example puzzle."""
        default = [
            [0,1,9, 0,0,2, 0,0,0],
            [4,7,0, 6,9,0, 0,0,1],
            [0,0,0, 4,0,0, 0,9,0],
            [8,9,4, 5,0,7, 0,0,0],
            [0,0,0, 0,0,0, 0,0,0],
            [0,0,0, 2,0,1, 9,5,8],
            [0,5,0, 0,0,6, 0,0,0],
            [6,0,0, 0,2,8, 0,7,9],
            [0,0,0, 1,0,0, 8,6,0]
        ]
        self.clues = [[default[r][c] != 0 for c in range(9)] for r in range(9)]
        self.grid.set_board(default, self.clues)
        self.init_solver(default)
        self.history.clear()
        self.status_label.setText("Example loaded. Ready.")

    def init_solver(self, board):
        """Initialize the C solver with the given board."""
        c_board = list_to_c_array(board)
        lib.sudoku_init(c_board)

    def get_current_board(self):
        """Return the board currently displayed in the grid."""
        return self.grid.get_board()

    def push_history(self, board, clues):
        """Save the current state for undo."""
        self.history.append(([row[:] for row in board],
                             [row[:] for row in clues]))

    def refresh_display(self):
        """Update the grid from the solver and update status."""
        c_board = (ctypes.c_int * 9 * 9)()
        lib.sudoku_get_board(c_board)
        solver_board = [[c_board[i][j] for j in range(9)] for i in range(9)]
        self.grid.set_board(solver_board, self.clues)

        unsolved = lib.sudoku_get_unsolved()
        if unsolved == 0:
            self.status_label.setText("Sudoku solved!")
        else:
            self.status_label.setText(f"Unsolved cells: {unsolved}")

    def solve_all(self):
        """Solve the entire puzzle."""
        board = self.get_current_board()
        clues_snapshot = [row[:] for row in self.clues]
        self.push_history(board, clues_snapshot)
        self.init_solver(board)
        while not lib.sudoku_is_solved():
            progress = lib.sudoku_step()
            if not progress:
                QMessageBox.information(self, "Info",
                                        "No further progress possible.")
                break
        self.refresh_display()
        if lib.sudoku_is_solved():
            QMessageBox.information(self, "Success!",
                                    "Sudoku solved completely!")

    def step(self):
        """Perform one solving step."""
        board = self.get_current_board()
        clues_snapshot = [row[:] for row in self.clues]
        self.push_history(board, clues_snapshot)
        self.init_solver(board)
        progress = lib.sudoku_step()
        self.refresh_display()
        if not progress:
            QMessageBox.information(self, "Info", "No progress made.")
        if lib.sudoku_is_solved():
            QMessageBox.information(self, "Success!", "Sudoku solved!")

    def undo(self):
        """Revert to the previous state."""
        if not self.history:
            QMessageBox.information(self, "Info", "Nothing to undo.")
            return
        prev_board, prev_clues = self.history.pop()
        self.clues = [row[:] for row in prev_clues]
        self.grid.set_board(prev_board, self.clues)
        self.init_solver(prev_board)
        self.refresh_display()
        self.status_label.setText("Undo applied.")

    def clear_board(self):
        """Clear the board and reset state."""
        empty = [[0]*9 for _ in range(9)]
        self.clues = [[False]*9 for _ in range(9)]
        self.grid.clear_all()
        self.init_solver(empty)
        self.history.clear()
        self.status_label.setText("Board cleared.")
        self.refresh_display()

    def toggle_candidates(self, checked):
        """Toggle visibility of candidate notes."""
        if checked:
            self.btn_candidates.setText("Hide Candidates")
        else:
            self.btn_candidates.setText("Show Candidates")
        self.grid.set_show_candidates(checked)
        self.refresh_display()


# ============================================================================
# ENTRY POINT
# ============================================================================

if __name__ == "__main__":
    app = QApplication(sys.argv)
    window = SudokuGUI()
    window.show()
    sys.exit(app.exec_())