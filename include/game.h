#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>

#define BOARD_SIZE 8

#define EMPTY 0
#define WHITE 'B'
#define BLACK 'N'

#define PAWN 'P'
#define ROOK 'T'
#define KNIGHT 'C'
#define BISHOP 'F'
#define QUEEN 'D'
#define KING 'R'

#define MODE_MENU 0
#define MODE_1V1 1
#define MODE_QUEENS_GAMBIT 2
#define MODE_CARO_KANN 3

typedef struct {
    char type;
    char color;
    int moved;
} Piece;

typedef struct {
    char column;
    int row;
} Position;

typedef struct {
    Piece **board;
    char player;
    int mode;
    int hasSelection;
    Position selection;
    int courseStep;
    const char *message;
    int over;
} Game;

/* creer la partie et le plateau */
Game *createGame(void);

/* lancer un mode : 1v1 ou une ouverture */
void startMode(Game *game, int mode);

/* clic sur une case du plateau */
void clickBoard(Game *game, Position square);

/* boucle du jeu */
void runGame(SDL_Window *window, SDL_Renderer *renderer, Game *game);

#endif
