#ifndef QUEEN_H
#define QUEEN_H

#include "board.h"

/* renvoie 1 si la dame peut aller de from a to, sinon 0 */
int queenMove(Piece **board, Position from, Position to);

#endif
