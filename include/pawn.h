#ifndef PAWN_H
#define PAWN_H

#include "board.h"

/* renvoie 1 si le pion peut aller de from a to, sinon 0 */
int pawnMove(Piece **board, Position from, Position to);

#endif
