CC = gcc
CFLAGS = -lncurses -I$(IDIR)

IDIR = ./include
SRCDIR = ./src

SOURCES = $(wildcard $(SRCDIR)/*.c)

all: sudoku run clear

sudoku:
	$(CC) $(CFLAGS) $(SOURCES) -o $@

run:
	./sudoku

clear:
	rm -f sudoku
