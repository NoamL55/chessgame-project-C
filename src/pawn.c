#include <stdlib.h>
#include "pawn.h"

/* deplacement pion */
int pawnMove(Piece **board, Position from, Position to)
{
    Piece pawn = board[from.row - 1][from.column - 'A'];
    Piece target = board[to.row - 1][to.column - 'A'];
    int direction = (pawn.color == WHITE) ? 1 : -1;
    int startRow = (pawn.color == WHITE) ? 2 : 7;
    int rowsMoved = to.row - from.row;
    int columnGap = abs(to.column - from.column);

    /* avancer tout droit sur une case vide */
    if (columnGap == 0 && target.type == EMPTY) {
        if (rowsMoved == direction)
            return 1;
        if (from.row == startRow && rowsMoved == 2 * direction
            && board[from.row + direction - 1][from.column - 'A'].type == EMPTY)
            return 1;
    }

    /* manger en diagonale */
    if (columnGap == 1 && rowsMoved == direction && target.type != EMPTY)
        return 1;

    return 0;
}
