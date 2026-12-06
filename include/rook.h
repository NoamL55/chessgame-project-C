#ifndef ROOK_H
#define ROOK_H

#include "board.h"

/* renvoie 1 si la tour peut aller de from a to, sinon 0 */
int rookMove(Piece **board, Position from, Position to);

#endif
