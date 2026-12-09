#include <stdio.h>
#include <stdlib.h>
#include "chesslib.h"

int main(int argc, char *argv[])
{
    Game *game = createGame();
    int row;

    (void)argc;
    (void)argv;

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

    return 0;
}
