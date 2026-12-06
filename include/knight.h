#ifndef KNIGHT_H
#define KNIGHT_H

#include "board.h"

/* renvoie 1 si le cavalier peut aller de from a to, sinon 0 */
int knightMove(Piece **board, Position from, Position to);

#endif
