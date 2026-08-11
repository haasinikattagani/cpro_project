#ifndef BOARD_H
#define BOARD_H

#define MAX_SIZE 20

typedef enum {
    EMPTY,
    RED,
    BLACK
} Cell;

typedef struct {
    Cell grid[MAX_SIZE][MAX_SIZE];
    int size;
} Board;

void board_init(Board *b, int size);
int  board_in_bounds(Board *b, int row, int col);
int  board_is_empty(Board *b, int row, int col);
void board_place(Board *b, int row, int col, Cell player);
void board_show(Board *b);

#endif
