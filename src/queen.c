#include "queen.h"
#include "rook.h"
#include "bishop.h"

/* deplacement dame : comme une tour ou comme un fou */
int queenMove(Piece **board, Position from, Position to)
{
    return rookMove(board, from, to) || bishopMove(board, from, to);
}
