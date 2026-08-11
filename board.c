#include <stdio.h>
#include "board.h"

void board_init(Board *b, int size) {
    b->size = size;
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            b->grid[r][c] = EMPTY;
        }
    }
}

int board_in_bounds(Board *b, int row, int col) {
    return row >= 0 && row < b->size && col >= 0 && col < b->size;
}

int board_is_empty(Board *b, int row, int col) {
    return b->grid[row][col] == EMPTY;
}

void board_place(Board *b, int row, int col, Cell player) {
    b->grid[row][col] = player;
}

static char cell_char(Cell c) {
    switch (c) {
        case RED:   return 'R';
        case BLACK: return 'B';
        default:    return '.';
    }
}

/* prints column headers along the top and row indices down the side
   so coordinates are easy to read off while playing */
void board_show(Board *b) {
    printf("    ");
    for (int c = 0; c < b->size; c++) {
        printf("%2d ", c);
    }
    printf("\n");

    for (int r = 0; r < b->size; r++) {
        printf("%2d  ", r);
        for (int c = 0; c < b->size; c++) {
            printf(" %c ", cell_char(b->grid[r][c]));
        }
        printf("\n");
    }
}
