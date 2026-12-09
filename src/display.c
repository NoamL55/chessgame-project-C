#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include "chesslib.h"

static void loadImages(SDL_Renderer *renderer, SDL_Texture *images[3][MAX_PIECE_TYPES])
{
    char colorLetters[3] = {' ', 'w', 'b'};
    char typeLetters[7] = {' ', 'P', 'R', 'N', 'B', 'Q', 'K'};
    char path[32];
    int color;
    int type;

    for (color = 0; color < 3; color++) {
        for (type = 0; type < MAX_PIECE_TYPES; type++) {
            images[color][type] = NULL;
        }
    }

    for (color = WHITE; color <= BLACK; color++) {
        for (type = PAWN; type <= KING; type++) {
            sprintf(path, "images/%c%c.png", colorLetters[color], typeLetters[type]);
            assert((images[color][type] = IMG_LoadTexture(renderer, path)) != NULL);
        }
    }
}

static void freeImages(SDL_Texture *images[3][MAX_PIECE_TYPES])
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

static void drawPluginPiece(SDL_Renderer *renderer, Piece piece, int x, int y)
{
    int centerX = x + SQUARE_SIZE / 2;
    int centerY = y + SQUARE_SIZE / 2;
    char symbol = '?';

    if (isPluginType(piece.type)) {
        symbol = getPlugin(piece.type)->symbol;
    }

    if (piece.color == WHITE) {
        filledCircleRGBA(renderer, centerX, centerY, 26, 255, 255, 255, 255);
        circleRGBA(renderer, centerX, centerY, 26, 0, 0, 0, 255);
        characterRGBA(renderer, centerX - 4, centerY - 4, symbol, 0, 0, 0, 255);
    } else {
        filledCircleRGBA(renderer, centerX, centerY, 26, 30, 30, 30, 255);
        circleRGBA(renderer, centerX, centerY, 26, 255, 255, 255, 255);
        characterRGBA(renderer, centerX - 4, centerY - 4, symbol, 255, 255, 255, 255);
    }
}

static void drawBoard(SDL_Renderer *renderer, Game *game, SDL_Texture *images[3][MAX_PIECE_TYPES], int hasSelection, Position selected)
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

                if (images[piece.color][piece.type] != NULL) {
                    SDL_RenderCopy(renderer, images[piece.color][piece.type], NULL, &rect);
                } else {
                    drawPluginPiece(renderer, piece, x, y);
                }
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

static void drawText(SDL_Renderer *renderer, const char *text, int y)
{
    int x = (WINDOW_SIZE - (int)strlen(text) * 8) / 2;

    stringRGBA(renderer, x, y, text, 0, 0, 0, 255);
}

static int showStart(SDL_Renderer *renderer)
{
    SDL_Event event;

    while (1) {
        boxRGBA(renderer, 0, 0, WINDOW_SIZE, WINDOW_SIZE, 245, 222, 179, 255);
        drawText(renderer, "ECHECS", 220);
        boxRGBA(renderer, 220, 290, 420, 350, 139, 69, 19, 255);
        stringRGBA(renderer, 300, 316, "JOUER", 255, 255, 255, 255);
        SDL_RenderPresent(renderer);

        SDL_WaitEvent(&event);
        if (event.type == SDL_QUIT) {
            return 0;
        }
        if (event.type == SDL_MOUSEBUTTONDOWN
            && event.button.x >= 220 && event.button.x <= 420
            && event.button.y >= 290 && event.button.y <= 350) {
            return 1;
        }
    }
}

static void drawResult(SDL_Renderer *renderer, Game *game, GameResult result)
{
    if (result == RESULT_NONE) {
        return;
    }

    boxRGBA(renderer, 200, 280, 440, 360, 255, 255, 255, 255);

    if (result == RESULT_CHECKMATE) {
        drawText(renderer, "ECHEC ET MAT", 300);
        if (game->player == WHITE) {
            drawText(renderer, "Les Noirs gagnent", 330);
        } else {
            drawText(renderer, "Les Blancs gagnent", 330);
        }
    } else {
        drawText(renderer, "PAT", 300);
        drawText(renderer, "Match nul", 330);
    }
}

void playWindow(Game *game)
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Texture *images[3][MAX_PIECE_TYPES];
    SDL_Event event;
    Position clicked;
    Position selected;
    int hasSelection = 0;
    int running = 1;
    GameResult result = RESULT_NONE;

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

    running = showStart(renderer);

    while (running) {
        drawBoard(renderer, game, images, hasSelection, selected);
        drawResult(renderer, game, result);
        SDL_RenderPresent(renderer);

        SDL_WaitEvent(&event);
        if (event.type == SDL_QUIT) {
            running = 0;
        } else if (event.type == SDL_MOUSEBUTTONDOWN && result == RESULT_NONE) {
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
