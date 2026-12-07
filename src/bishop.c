#include <stdlib.h>
#include "chesslib.h"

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

    /* le chemin doit etre vide : on part de la case juste apres from */
    current.row = from.row + rowStep;
    current.column = from.column + columnStep;

    while (current.row != to.row) {
        if (getPiece(board, current).type != EMPTY) {
            return 0;
        }
        current.row += rowStep;
        current.column += columnStep;
    }

    /* aucune piece sur le chemin : le coup est permis */
    return 1;
}
