#include "chesslib.h"

/* deplacement de la dame */
int queenMove(Piece **board, Position from, Position to)
{
    /* la dame : comme une tour OU comme un fou */
    return rookMove(board, from, to) || bishopMove(board, from, to);
}
