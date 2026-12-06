#ifndef KING_H
#define KING_H

#include "board.h"

/* renvoie 1 si le roi peut aller de from a to, sinon 0 */
int kingMove(Piece **board, Position from, Position to);

#endif
