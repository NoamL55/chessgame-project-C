#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include "game.h"
#include "display.h"

int main(int argc, char *argv[])
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    Game *game = NULL;
    int row;

    /* creation de la fenetre SDL */
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    if (SDL_CreateWindowAndRenderer(WINDOW_SIZE, WINDOW_SIZE, SDL_WINDOW_SHOWN, &window, &renderer) != 0) {
        fprintf(stderr, "Erreur SDL_CreateWindowAndRenderer : %s\n", SDL_GetError());
        SDL_Quit();
        exit(EXIT_FAILURE);
    }
    SDL_SetWindowTitle(window, "Echecs ESGI");

    game = createGame();
    runGame(window, renderer, game);

    /* liberation : dans l'ordre inverse des malloc et calloc */
    for (row = 0; row < BOARD_SIZE; row++) {
        free(game->board[row]);
        game->board[row] = NULL;
    }
    free(game->board);
    game->board = NULL;
    free(game);
    game = NULL;

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
