#include <stdlib.h>
#include "chesslib.h"

/* deplacement du cavalier */
int knightMove(Piece **board, Position from, Position to)
{
    int rowGap = abs(to.row - from.row);
    int columnGap = abs(to.column - from.column);

    /* il saute par-dessus les pieces : pas besoin de verifier le chemin */
    (void)board;

    /* en L : 2 cases dans un sens et 1 dans l'autre */
    return (rowGap == 2 && columnGap == 1) || (rowGap == 1 && columnGap == 2);
}
