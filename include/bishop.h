#ifndef BISHOP_H
#define BISHOP_H

#include "board.h"

/* renvoie 1 si le fou peut aller de from a to, sinon 0 */
int bishopMove(Piece **board, Position from, Position to);

#endif
