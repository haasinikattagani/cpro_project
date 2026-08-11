#include <stdio.h>
#include <string.h>
#include "input.h"
#include "board.h"

static void print_help(void) {
    printf("Commands:\n");
    printf("  new <size>       start a new game on an n x n board\n");
    printf("  place <row> <col> place a peg for the current player\n");
    printf("  show             print the board\n");
    printf("  help             show this message\n");
    printf("  quit             exit\n");
}

void input_loop(Game *g) {
    char line[128];
    char cmd[32];

    printf("Twixt - command line edition\n");
    print_help();
    game_show(g);

    while (1) {
        printf("> ");
        if (!fgets(line, sizeof(line), stdin)) {
            break;
        }

        if (sscanf(line, "%31s", cmd) != 1) {
            continue;
        }

        if (strcmp(cmd, "new") == 0) {
            int size;
            if (sscanf(line, "%*s %d", &size) == 1 && size > 2 && size <= MAX_SIZE) {
                game_new(g, size);
                printf("New %dx%d board.\n", size, size);
                game_show(g);
            } else {
                printf("Usage: new <size>   (3-%d)\n", MAX_SIZE);
            }

        } else if (strcmp(cmd, "place") == 0) {
            int row, col;
            if (sscanf(line, "%*s %d %d", &row, &col) == 2) {
                if (game_place(g, row, col)) {
                    game_show(g);
                }
            } else {
                printf("Usage: place <row> <col>\n");
            }

        } else if (strcmp(cmd, "show") == 0) {
            game_show(g);

        } else if (strcmp(cmd, "help") == 0) {
            print_help();

        } else if (strcmp(cmd, "quit") == 0 || strcmp(cmd, "exit") == 0) {
            break;

        } else {
            printf("Not a recognised command - type 'help' to see the list.\n");
        }
    }
}
