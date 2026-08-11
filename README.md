# Twixt Game (CLI, C)

A command-line implementation of Twixt. Two players, Red and Black, take
turns placing pegs on an n x n grid. Pegs of the same colour connect when
they're a knight's move apart (like a knight in chess). Red wins by
connecting the top row to the bottom row; Black wins by connecting the left
column to the right column.

## Build

```bash
make
```

## Run

```bash
./twixt
```

## Commands

```
new <size>         start a new game on an n x n board (3-20)
place <row> <col>  place a peg for whoever's turn it is
show               print the current board
help               list commands
quit               exit
```

## How it works

- `board.c/.h` — the grid itself: a fixed-size 2D array of cell states
  (empty / red / black), plus bounds checking and printing.
- `game.c/.h` — turn tracking, move validation, and the win check. Win
  detection is a recursive walk that starts from every one of the current
  player's pegs on their starting edge and follows knight-move connections
  outward, stopping as soon as it reaches the opposite edge.
- `input.c/.h` — reads a line at a time from stdin, parses out the command
  and its arguments, and calls into the game module.
- `main.c` — starts a default 8x8 game and hands off to the input loop.

## Known limitations

- Board size is capped at 20x20 (fixed-size array, no dynamic allocation).
- No undo, and no way to reset without starting an entirely new board.
- Connections are inferred purely from same-colour adjacency by knight
  move — there's no separate "bridge" object like the real board game uses,
  so it's a simplified version of the actual rules.
