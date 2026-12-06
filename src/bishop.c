#include <stdlib.h>
#include "bishop.h"

/* deplacement du fou */
int bishopMove(Piece **board, Position from, Position to)
{
    int rowStep = 0;
    int columnStep = 0;
    Position current;

    /* le fou va en diagonale : autant de lignes que de colonnes */
    if (abs(to.row - from.row) != abs(to.column - from.column)) {
        return 0;
    }

    /* le pas : sur une diagonale, on change toujours de ligne et de colonne */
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

    /* TODO 3 : verifie que le chemin est vide.
       current commence a la case juste apres from :
       current.row = from.row + rowStep;  current.column = from.column + columnStep;
       Tant que current.row != to.row :
         - si getPiece(board, current).type != EMPTY : return 0;
         - avance : current.row += rowStep;  current.column += columnStep; */


    /* TODO 4 : le chemin est libre : return 1; */

    (void)board;
    (void)rowStep;
    (void)columnStep;
    (void)current;
    return 0;
}
