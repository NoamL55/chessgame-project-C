#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include "chesslib.h"

/* charge les 12 images : images[couleur][type], ex : images[WHITE][PAWN] */
static void loadImages(SDL_Renderer *renderer, SDL_Texture *images[3][7])
{
    char colorLetters[3] = {' ', 'w', 'b'};
    char typeLetters[7] = {' ', 'P', 'R', 'N', 'B', 'Q', 'K'};
    char path[32];
    int color;
    int type;

    /* WHITE vaut 1 et BLACK vaut 2 ; PAWN vaut 1 ... KING vaut 6 */
    for (color = WHITE; color <= BLACK; color++) {
        for (type = PAWN; type <= KING; type++) {
            sprintf(path, "images/%c%c.png", colorLetters[color], typeLetters[type]);
            assert((images[color][type] = IMG_LoadTexture(renderer, path)) != NULL);
        }
    }
}

/* libere les 12 images */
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

/* dessine les 64 cases, les pieces, et un petit carre noir sur chaque case
   ou la piece selectionnee peut aller */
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

    /* on demande une seule fois par dessin si chaque roi est en echec */
    inCheck[NONE] = 0;
    inCheck[WHITE] = isInCheck(game, WHITE);
    inCheck[BLACK] = isInCheck(game, BLACK);

    for (row = 0; row < BOARD_SIZE; row++) {
        for (column = 0; column < BOARD_SIZE; column++) {
            /* coin en haut a gauche de la case. La rangee 8 est en haut de la
               fenetre, donc on retourne les lignes : BOARD_SIZE - 1 - row. */
            x = column * SQUARE_SIZE;
            y = (BOARD_SIZE - 1 - row) * SQUARE_SIZE;

            /* marron ou beige, en alternance */
            if ((row + column) % 2 == 0) {
                boxRGBA(renderer, x, y, x + SQUARE_SIZE, y + SQUARE_SIZE, 139, 69, 19, 255);
            } else {
                boxRGBA(renderer, x, y, x + SQUARE_SIZE, y + SQUARE_SIZE, 245, 222, 179, 255);
            }

            piece = board[row][column];

            /* roi en echec : carre rouge un peu transparent, derriere la piece.
               Le dernier nombre est l'opacite (0 a 255) : 120 laisse voir le roi. */
            if (piece.type == KING && inCheck[piece.color] == 1) {
                boxRGBA(renderer, x, y, x + SQUARE_SIZE, y + SQUARE_SIZE, 255, 0, 0, 120);
            }

            /* la piece de la case, s'il y en a une */
            if (piece.type != EMPTY) {
                /* le rectangle ou l'image est dessinee : 60 x 60, centre dans la case */
                rect.x = x + 10;
                rect.y = y + 10;
                rect.w = 60;
                rect.h = 60;

                SDL_RenderCopy(renderer, images[piece.color][piece.type], NULL, &rect);
            }

            /* la case en cours, comme on la lit sur l'echiquier : ex E4 */
            current.column = 'A' + column;
            current.row = row + 1;

            /* piece selectionnee qui peut aller ici : petit carre noir au milieu */
            if (hasSelection && isValidMove(game, selected, current) == 1) {
                boxRGBA(renderer, x + 30, y + 30, x + 50, y + 50, 0, 0, 0, 255);
            }
        }
    }
}

/* la case de la fenetre ou l'on a clique, a partir des pixels x et y */
static Position squareAt(int x, int y)
{
    Position position;

    /* x / SQUARE_SIZE : le numero de la colonne (0 a 7), donc 'A' a 'H' */
    position.column = 'A' + x / SQUARE_SIZE;

    /* y / SQUARE_SIZE compte depuis le haut, la rangee 8 est en haut : on retourne */
    position.row = BOARD_SIZE - y / SQUARE_SIZE;

    return position;
}

/* le titre de la fenetre selon le mode choisi dans le menu */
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

/* la fenetre : ouverture, boucle des evenements, fermeture */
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
    GameResult result = RESULT_NONE;   /* RESULT_NONE tant que la partie continue */
    int hovered = -1;                  /* bouton de l'ecran de fin sous la souris */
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

    /* le menu d'abord : si on ferme la fenetre ou clique QUITTER, on s'arrete */
    game->mode = showMenu(renderer);
    if (game->mode == MODE_QUIT) {
        running = 0;
    }
    setTitle(window, game->mode);

    while (running) {
        drawBoard(renderer, game, images, hasSelection, selected);

        /* partie finie : l'ecran de fin par-dessus le plateau */
        if (result != RESULT_NONE) {
            drawEndScreen(renderer, game, result, hovered);
        }
        SDL_RenderPresent(renderer);

        /* on attend un evenement : la croix de la fenetre arrete la boucle */
        SDL_WaitEvent(&event);
        if (event.type == SDL_QUIT) {
            running = 0;
        } else if (result != RESULT_NONE) {
            /* partie finie : seuls les 2 boutons de l'ecran de fin comptent */
            if (event.type == SDL_MOUSEMOTION) {
                hovered = endButtonAt(event.motion.x, event.motion.y);
            } else if (event.type == SDL_MOUSEBUTTONDOWN) {
                button = endButtonAt(event.button.x, event.button.y);

                if (button == 0) {
                    /* MENU : nouvelle partie, puis on rechoisit le mode */
                    resetGame(game);
                    result = RESULT_NONE;
                    hovered = -1;
                    game->mode = showMenu(renderer);
                    if (game->mode == MODE_QUIT) {
                        running = 0;
                    }
                    setTitle(window, game->mode);
                } else if (button == 1) {
                    /* QUITTER */
                    running = 0;
                }
            }
        } else if (event.type == SDL_MOUSEBUTTONDOWN) {
            clicked = squareAt(event.button.x, event.button.y);

            if (!hasSelection) {
                /* premier clic : on choisit une piece du joueur en cours */
                if (getPiece(game->board, clicked).color == game->player) {
                    selected = clicked;
                    hasSelection = 1;
                }
            } else {
                /* deuxieme clic : on joue le coup s'il est permis, puis c'est
                   a l'autre joueur */
                if (isValidMove(game, selected, clicked) == 1) {
                    movePiece(game, selected, clicked);
                    if (game->player == WHITE) {
                        game->player = BLACK;
                    } else {
                        game->player = WHITE;
                    }

                    /* le nouveau joueur peut-il jouer ? sinon mat ou pat */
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