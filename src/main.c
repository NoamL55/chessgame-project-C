#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int main(void)
{
    Game *game = createGame();
    int row;

    playGame(game);

    for (row = 0; row < BOARD_SIZE; row++) {
        free(game->board[row]);
        game->board[row] = NULL;
    }
    free(game->board);
    game->board = NULL;
    free(game);
    game = NULL;

    return 0;
}
