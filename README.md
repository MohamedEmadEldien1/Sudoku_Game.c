# Sudoku in C

A command line Sudoku game in C. It generates a puzzle, lets you fill it in, and tells you when you have solved it.

## Build and run

    gcc -O2 -o sudoku sudoku.c
    ./sudoku

The program asks for a difficulty before it starts: 1 for easy (36 empty cells), 2 for medium (46), 3 for hard (54). Pressing Enter without a number gives medium.

## Commands

| Command | What it does |
| --- | --- |
| `r c v` | put value v (1 to 9) in row r, column c |
| `r c 0` | clear a cell you filled in |
| `h` | fill one random empty cell as a hint |
| `k` | compare your numbers with the solution and list the wrong ones |
| `s` | show the solution and give up |
| `?` | show the help |
| `q` | quit |

Rows and columns are numbered 1 to 9. The puzzle's own numbers print in bold, the numbers you enter print in colour, and empty cells print as dots. A move that breaks the row, column or box rule is rejected with a message instead of being placed.

## How the puzzle is generated

The program first fills a complete grid by random backtracking: it walks the cells in order, tries the numbers 1 to 9 in a shuffled order at each cell, and backs out when it gets stuck.

It then removes cells one at a time in random order. After each removal it runs a solution counter over a copy of the board, and that counter stops as soon as it finds a second solution. If the board still has exactly one solution the cell stays empty, and if the removal opened up more than one solution the number goes back. That is what keeps every generated puzzle uniquely solvable.
