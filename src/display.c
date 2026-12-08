#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include "chesslib.h"

static void loadImages(SDL_Renderer *renderer, SDL_Texture *images[3][7])
{
    char colorLetters[3] = {' ', 'w', 'b'};
    char typeLetters[7] = {' ', 'P', 'R', 'N', 'B', 'Q', 'K'};
    char path[32];
    int color;
    int type;

    for (color = WHITE; color <= BLACK; color++) {
        for (type = PAWN; type <= KING; type++) {
            sprintf(path, "images/%c%c.png", colorLetters[color], typeLetters[type]);
            assert((images[color][type] = IMG_LoadTexture(renderer, path)) != NULL);
        }
    }
}

static void freeImages(SDL_Texture *images[3][7])
{
    int color;
    int type;

    for (color = WHITE; color <= BLACK; color++) {
        for (type = PAWN; type <= KING; type++) {
            SDL_DestroyTexture(images[color][type]);
            images[color][type] = NULL;
        }
    }
}

static void drawBoard(SDL_Renderer *renderer, Game *game, SDL_Texture *images[3][7], int hasSelection, Position selected)
{
    Piece **board = game->board;
    int row;
    int column;
    int x;
    int y;
    Piece piece;
    Position current;
    SDL_Rect rect = {0, 0, 0, 0};
    int inCheck[3];

    inCheck[NONE] = 0;
    inCheck[WHITE] = isInCheck(game, WHITE);
    inCheck[BLACK] = isInCheck(game, BLACK);

    for (row = 0; row < BOARD_SIZE; row++) {
        for (column = 0; column < BOARD_SIZE; column++) {
            x = column * SQUARE_SIZE;
            y = (BOARD_SIZE - 1 - row) * SQUARE_SIZE;

            if ((row + column) % 2 == 0) {
                boxRGBA(renderer, x, y, x + SQUARE_SIZE, y + SQUARE_SIZE, 139, 69, 19, 255);
            } else {
                boxRGBA(renderer, x, y, x + SQUARE_SIZE, y + SQUARE_SIZE, 245, 222, 179, 255);
            }

            piece = board[row][column];

            if (piece.type == KING && inCheck[piece.color] == 1) {
                boxRGBA(renderer, x, y, x + SQUARE_SIZE, y + SQUARE_SIZE, 255, 0, 0, 120);
            }

            if (piece.type != EMPTY) {
                rect.x = x + 10;
                rect.y = y + 10;
                rect.w = 60;
                rect.h = 60;

                SDL_RenderCopy(renderer, images[piece.color][piece.type], NULL, &rect);
            }

            current.column = 'A' + column;
            current.row = row + 1;

            if (hasSelection && isValidMove(game, selected, current) == 1) {
                boxRGBA(renderer, x + 30, y + 30, x + 50, y + 50, 0, 0, 0, 255);
            }
        }
    }
}

static Position squareAt(int x, int y)
{
    Position position;

    position.column = 'A' + x / SQUARE_SIZE;

    position.row = BOARD_SIZE - y / SQUARE_SIZE;

    return position;
}

static void setTitle(SDL_Window *window, GameMode mode)
{
    if (mode == MODE_VS) {
        SDL_SetWindowTitle(window, "Echecs - 2 joueurs");
    } else if (mode == MODE_IA1) {
        SDL_SetWindowTitle(window, "Echecs - contre l'IA niveau 1");
    } else if (mode == MODE_IA2) {
        SDL_SetWindowTitle(window, "Echecs - contre l'IA niveau 2");
    } else {
        SDL_SetWindowTitle(window, "Echecs");
    }
}

void playWindow(Game *game)
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Texture *images[3][7];
    SDL_Event event;
    Position clicked;
    Position selected;
    int hasSelection = 0;
    int running = 1;
    GameResult result = RESULT_NONE;
    int button;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    if (SDL_CreateWindowAndRenderer(WINDOW_SIZE, WINDOW_SIZE, SDL_WINDOW_SHOWN,
                                    &window, &renderer) != 0) {
        fprintf(stderr, "Erreur SDL : %s\n", SDL_GetError());
        SDL_Quit();
        exit(EXIT_FAILURE);
    }
    SDL_SetWindowTitle(window, "Echecs");
    IMG_Init(IMG_INIT_PNG);
    loadImages(renderer, images);

    game->mode = showMenu(renderer);
    if (game->mode == MODE_QUIT) {
        running = 0;
    }
    setTitle(window, game->mode);

    while (running) {
        drawBoard(renderer, game, images, hasSelection, selected);

        if (result != RESULT_NONE) {
            drawEndScreen(renderer, game, result);
        }
        SDL_RenderPresent(renderer);

        SDL_WaitEvent(&event);
        if (event.type == SDL_QUIT) {
            running = 0;
        } else if (result != RESULT_NONE) {
            if (event.type == SDL_MOUSEBUTTONDOWN) {
                button = endButtonAt(event.button.x, event.button.y);

                if (button == 0) {
                    resetGame(game);
                    result = RESULT_NONE;
                    game->mode = showMenu(renderer);
                    if (game->mode == MODE_QUIT) {
                        running = 0;
                    }
                    setTitle(window, game->mode);
                } else if (button == 1) {
                    running = 0;
                }
            }
        } else if (event.type == SDL_MOUSEBUTTONDOWN) {
            clicked = squareAt(event.button.x, event.button.y);

            if (!hasSelection) {
                if (getPiece(game->board, clicked).color == game->player) {
                    selected = clicked;
                    hasSelection = 1;
                }
            } else {
                if (isValidMove(game, selected, clicked) == 1) {
                    movePiece(game, selected, clicked);
                    if (game->player == WHITE) {
                        game->player = BLACK;
                    } else {
                        game->player = WHITE;
                    }

                    result = gameResult(game);
                }
                hasSelection = 0;
            }
        }
    }

    freeImages(images);
    IMG_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}