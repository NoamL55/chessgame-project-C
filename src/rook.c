#include "chesslib.h"

int rookMove(Piece **board, Position from, Position to)
{
    int rowStep = 0;
    int columnStep = 0;
    Position current;

    if (from.column != to.column && from.row != to.row) {
        return 0;
    }

    if (to.row > from.row) {
        rowStep = 1;
    } else if (to.row < from.row) {
        rowStep = -1;
    }
    if (to.column > from.column) {
        columnStep = 1;
    } else if (to.column < from.column) {
        columnStep = -1;
    }

    current.row = from.row + rowStep;
    current.column = from.column + columnStep;

    while (current.row != to.row || current.column != to.column) {
        if (getPiece(board, current).type != EMPTY) {
            return 0;
        }

        current.row += rowStep;
        current.column += columnStep;
    }

    return 1;
}
