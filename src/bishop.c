#include <stdlib.h>
#include "bishop.h"

/* deplacement fou */
int bishopMove(Piece **board, Position from, Position to)
{
    int rowStep = (to.row > from.row) ? 1 : -1;
    int columnStep = (to.column > from.column) ? 1 : -1;
    Position current;

    if (abs(to.row - from.row) != abs(to.column - from.column))
        return 0;

    /* toutes les cases de la diagonale doivent etre vides */
    current.row = from.row + rowStep;
    current.column = from.column + columnStep;
    while (current.row != to.row) {
        if (board[current.row - 1][current.column - 'A'].type != EMPTY)
            return 0;
        current.row += rowStep;
        current.column += columnStep;
    }
    return 1;
}
