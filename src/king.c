#include <stdlib.h>
#include "king.h"

/* deplacement roi (avec le roque) */
int kingMove(Piece **board, Position from, Position to)
{
    Piece king = board[from.row - 1][from.column - 'A'];
    Piece rook;
    char rookColumn;
    int step;
    Position current;

    /* une case dans n'importe quelle direction */
    if (abs(to.row - from.row) <= 1 && abs(to.column - from.column) <= 1)
        return 1;

    /* roque : le roi n'a pas bouge et avance de 2 cases vers sa tour */
    if (king.moved || to.row != from.row || abs(to.column - from.column) != 2)
        return 0;

    rookColumn = (to.column > from.column) ? 'H' : 'A';
    rook = board[from.row - 1][rookColumn - 'A'];
    if (rook.type != ROOK || rook.color != king.color || rook.moved)
        return 0;

    /* les cases entre le roi et la tour doivent etre vides */
    step = (to.column > from.column) ? 1 : -1;
    current.row = from.row;
    current.column = from.column + step;
    while (current.column != rookColumn) {
        if (board[current.row - 1][current.column - 'A'].type != EMPTY)
            return 0;
        current.column += step;
    }
    return 1;
}
