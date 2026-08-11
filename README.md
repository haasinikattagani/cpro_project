# Twixt Game (C, CLI)

A command-line version of Twixt, built in C for my first-semester
programming coursework. Two players, Red and Black, take turns placing
pegs on a grid — pegs of the same color connect if they're a knight's
move apart (like a knight in chess). Red wins by connecting the top row
to the bottom row, Black wins by connecting the left column to the right.

## Build & Run

```bash
make
./twixt
```

## Commands

```
new <size>         start a new game on an n x n board
place <row> <col>  place a peg
show               print the board
quit               exit
```

## How it's organized

- `board.c/.h` — the grid itself, plus bounds and occupancy checks
- `game.c/.h` — turns, move validation, and the win check (a recursive
  walk that follows knight-move connections from one edge to the other)
- `input.c/.h` — reads and parses commands from the terminal
- `main.c` — starts the game
