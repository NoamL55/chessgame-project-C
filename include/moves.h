#ifndef MOVES_H
#define MOVES_H

#include "game.h"

/* verif deplacement selon la piece */
int isValidMove(Piece **board, Position from, Position to);

/* deplace la piece (avec roque et promotion) */
void movePiece(Piece **board, Position from, Position to);

#endif
