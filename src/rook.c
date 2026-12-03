#include "rook.h"

/* deplacement tour */
int rookMove(Piece **board, Position from, Position to)
{
    int rowStep = 0;
    int columnStep = 0;
    Position current;

    if (from.row != to.row && from.column != to.column)
        return 0;

    if (to.row > from.row)
        rowStep = 1;
    if (to.row < from.row)
        rowStep = -1;
    if (to.column > from.column)
        columnStep = 1;
    if (to.column < from.column)
        columnStep = -1;

    /* toutes les cases entre le depart et l'arrivee doivent etre vides */
    current.row = from.row + rowStep;
    current.column = from.column + columnStep;
    while (current.row != to.row || current.column != to.column) {
        if (board[current.row - 1][current.column - 'A'].type != EMPTY)
            return 0;
        current.row += rowStep;
        current.column += columnStep;
    }
    return 1;
}
