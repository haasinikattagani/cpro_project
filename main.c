#include "game.h"
#include "input.h"

int main(void) {
    Game g;
    game_new(&g, 8);   /* default 8x8 board, can be resized with "new" */
    input_loop(&g);
    return 0;
}
