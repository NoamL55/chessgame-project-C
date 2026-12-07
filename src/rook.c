#include "chesslib.h"

/* deplacement de la tour */
int rookMove(Piece **board, Position from, Position to)
{
    int rowStep = 0;
    int columnStep = 0;
    Position current;

    /* la tour va tout droit : sur une ligne ou sur une colonne */
    if (from.column != to.column && from.row != to.row) {
        return 0;
    }

    /* le pas : la direction dans laquelle on avance, case par case */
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

    /* le chemin doit etre vide : on part de la case juste apres from */
    current.row = from.row + rowStep;
    current.column = from.column + columnStep;

    while (current.row != to.row || current.column != to.column) {
        if (getPiece(board, current).type != EMPTY) {
            return 0;
        }

        /* on avance d'un pas */
        current.row += rowStep;
        current.column += columnStep;
    }

    /* aucune piece sur le chemin : le coup est permis */
    return 1;
}
