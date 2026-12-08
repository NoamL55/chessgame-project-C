#include <stdlib.h>
#include "chesslib.h"

int pawnMove(Piece **board, Position from, Position to)
{
    Piece pawn = getPiece(board, from);
    Piece target = getPiece(board, to);
    int direction = 0;
    int startRow = 0;
    int rowsMoved = to.row - from.row;
    int columnGap = abs(to.column - from.column);
    Position middle;

    if (pawn.color == WHITE) {
        direction = 1;
        startRow = 2;
    } else {
        direction = -1;
        startRow = 7;
    }

    if (columnGap == 0 && target.type == EMPTY && rowsMoved == direction) {
        return 1;
    }

    middle.column = from.column;
    middle.row = from.row + direction;

    if (columnGap == 0 && target.type == EMPTY && from.row == startRow
        && rowsMoved == 2 * direction && getPiece(board, middle).type == EMPTY) {
        return 1;
    }

    if (columnGap == 1 && rowsMoved == direction && target.type != EMPTY) {
        return 1;
    }

    return 0;
}
