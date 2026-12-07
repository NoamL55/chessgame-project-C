#include <stdlib.h>
#include "chesslib.h"

/* deplacement du roi */
int kingMove(Piece **board, Position from, Position to)
{
    int rowGap = abs(to.row - from.row);
    int columnGap = abs(to.column - from.column);

    (void)board;

    /* une seule case, dans toutes les directions */
    return rowGap <= 1 && columnGap <= 1;
}
