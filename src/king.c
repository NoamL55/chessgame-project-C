#include <stdlib.h>
#include "chesslib.h"

int kingMove(Piece **board, Position from, Position to)
{
    int rowGap = abs(to.row - from.row);
    int columnGap = abs(to.column - from.column);

    (void)board;

    return rowGap <= 1 && columnGap <= 1;
}
