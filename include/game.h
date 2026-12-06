#ifndef GAME_H
#define GAME_H

#include "board.h"

/* toute la partie : le plateau et le joueur dont c'est le tour */
typedef struct Game Game;
struct Game {
    Piece **board;
    Color player;
};

/* cree la partie : reserve la memoire, place les pieces, les Blancs commencent */
Game *createGame(void);

/* renvoie 1 si le coup de from a to est permis, sinon 0 */
int isValidMove(Game *game, Position from, Position to);

/* deplace la piece de from a to, et vide la case from */
void movePiece(Game *game, Position from, Position to);

/* un tour de jeu : renvoie 1 pour continuer, 0 pour arreter la partie */
int playTurn(Game *game);

/* la partie : affiche le plateau, puis rejoue des tours jusqu'a la fin */
void playGame(Game *game);

#endif
