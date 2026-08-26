# ============================================================================
# Makefile for Sudoku Solver
# ============================================================================
# Description:
#   Builds the shared library (libsudoku.so) and the command-line interface
#   (sudoku_cli). The library is used by both the CLI and the Python GUI.
#
# Usage:
#   make          : build everything
#   make clean    : remove build artifacts
# ============================================================================

CC       = gcc
CFLAGS   = -fPIC -I./include -Wall -Wextra -O2
LDFLAGS  = -shared
LDFLAGS_CLI = -L./build -lsudoku -Wl,-rpath=./build

SRCDIR   = ./src
OBJDIR   = ./obj
BUILDDIR = ./build

# Source files for the library (all .c except main.c)
SOURCES_LIB = $(SRCDIR)/box.c \
              $(SRCDIR)/square.c \
              $(SRCDIR)/row.c \
              $(SRCDIR)/puzzle.c \
              $(SRCDIR)/globals.c
OBJECTS_LIB = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES_LIB))
TARGET_LIB  = $(BUILDDIR)/libsudoku.so

# Source for the CLI
MAIN_SRC   = $(SRCDIR)/main.c
TARGET_CLI = $(BUILDDIR)/sudoku_cli

# ----------------------------------------------------------------------------
# Targets
# ----------------------------------------------------------------------------

all: $(TARGET_LIB) $(TARGET_CLI)

$(TARGET_LIB): $(OBJECTS_LIB)
	mkdir -p $(BUILDDIR)
	$(CC) $(LDFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET_CLI): $(MAIN_SRC) $(TARGET_LIB)
	mkdir -p $(BUILDDIR)
	$(CC) -I./include -o $@ $< $(LDFLAGS_CLI)

clean:
	rm -rf $(OBJDIR) $(BUILDDIR)

.PHONY: all clean