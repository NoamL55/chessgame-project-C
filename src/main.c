#include <stdio.h>
#include <stdlib.h>
#include "chesslib.h"

int main(int argc, char *argv[])
{
    Game *game = NULL;
    int row;
    int i;

    /* Les plugins doivent etre charges AVANT createGame (qui place les pieces). */
    for (i = 1; i < argc; i++) {
        loadPlugin(argv[i]);
    }

    game = createGame();

    playWindow(game);

    for (row = 0; row < BOARD_SIZE; row++) {
        free(game->board[row]);
        game->board[row] = NULL;
    }
    free(game->board);
    game->board = NULL;
    free(game->moves);
    game->moves = NULL;
    free(game);
    game = NULL;

    unloadPlugins();

    return 0;
}
