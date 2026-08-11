#ifndef GAME_H
#define GAME_H

#include "board.h"

typedef struct {
    Board board;
    Cell turn;
    int over;
    Cell winner;
} Game;

void game_new(Game *g, int size);
int  game_place(Game *g, int row, int col);
void game_show(Game *g);

#endif
