#include "chesslib.h"

int queenMove(Piece **board, Position from, Position to)
{
    return rookMove(board, from, to) || bishopMove(board, from, to);
}
