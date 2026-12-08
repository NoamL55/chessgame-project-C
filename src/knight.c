#include <stdlib.h>
#include "chesslib.h"

int knightMove(Piece **board, Position from, Position to)
{
    int rowGap = abs(to.row - from.row);
    int columnGap = abs(to.column - from.column);

    (void)board;

    return (rowGap == 2 && columnGap == 1) || (rowGap == 1 && columnGap == 2);
}
