#include <stdio.h>
#include "game.h"

/* the 8 knight-move offsets, same idea as a knight in chess -
   two pegs are "connected" if one is a knight's move from the other */
static const int KNIGHT_DR[8] = { 1,  1, -1, -1,  2,  2, -2, -2 };
static const int KNIGHT_DC[8] = { 2, -2,  2, -2,  1, -1,  1, -1 };

/* recursively walks connected pegs of the same colour starting from
   (r, c). returns 1 as soon as it reaches the target edge for that
   player - row size-1 for red, column size-1 for black */
static int walk(Board *b, int r, int c, Cell player, int visited[MAX_SIZE][MAX_SIZE]) {
    visited[r][c] = 1;

    if (player == RED && r == b->size - 1)   return 1;
    if (player == BLACK && c == b->size - 1) return 1;

    for (int i = 0; i < 8; i++) {
        int nr = r + KNIGHT_DR[i];
        int nc = c + KNIGHT_DC[i];

        if (board_in_bounds(b, nr, nc) &&
            !visited[nr][nc] &&
            b->grid[nr][nc] == player) {
            if (walk(b, nr, nc, player, visited)) {
                return 1;
            }
        }
    }
    return 0;
}

/* red needs a connected path from row 0 to the last row,
   black needs one from column 0 to the last column */
static int check_win(Board *b, Cell player) {
    int visited[MAX_SIZE][MAX_SIZE] = {0};

    if (player == RED) {
        for (int c = 0; c < b->size; c++) {
            if (b->grid[0][c] == RED && !visited[0][c]) {
                if (walk(b, 0, c, RED, visited)) return 1;
            }
        }
    } else {
        for (int r = 0; r < b->size; r++) {
            if (b->grid[r][0] == BLACK && !visited[r][0]) {
                if (walk(b, r, 0, BLACK, visited)) return 1;
            }
        }
    }
    return 0;
}

void game_new(Game *g, int size) {
    board_init(&g->board, size);
    g->turn = RED;
    g->over = 0;
    g->winner = EMPTY;
}

int game_place(Game *g, int row, int col) {
    if (g->over) {
        printf("Game is already over - %s won. Start a new game to keep playing.\n",
               g->winner == RED ? "Red" : "Black");
        return 0;
    }

    if (!board_in_bounds(&g->board, row, col)) {
        printf("That's off the board.\n");
        return 0;
    }

    if (!board_is_empty(&g->board, row, col)) {
        printf("That cell is already taken.\n");
        return 0;
    }

    board_place(&g->board, row, col, g->turn);

    if (check_win(&g->board, g->turn)) {
        g->over = 1;
        g->winner = g->turn;
        printf("%s connects the board - %s wins!\n",
               g->turn == RED ? "Red" : "Black",
               g->turn == RED ? "Red" : "Black");
        return 1;
    }

    g->turn = (g->turn == RED) ? BLACK : RED;
    return 1;
}

void game_show(Game *g) {
    board_show(&g->board);
    if (!g->over) {
        printf("%s to move.\n", g->turn == RED ? "Red" : "Black");
    }
}
