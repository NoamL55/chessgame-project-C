#include <stdlib.h>
#include "chesslib.h"

int bishopMove(Piece **board, Position from, Position to)
{
    int rowStep = 0;
    int columnStep = 0;
    Position current;

    if (abs(to.row - from.row) != abs(to.column - from.column)) {
        return 0;
    }

    if (to.row > from.row) {
        rowStep = 1;
    } else {
        rowStep = -1;
    }
    if (to.column > from.column) {
        columnStep = 1;
    } else {
        columnStep = -1;
    }

    current.row = from.row + rowStep;
    current.column = from.column + columnStep;

    while (current.row != to.row) {
        if (getPiece(board, current).type != EMPTY) {
            return 0;
        }
        current.row += rowStep;
        current.column += columnStep;
    }

    return 1;
}
