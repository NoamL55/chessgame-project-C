#include <stdlib.h>
#include "chesslib.h"

/* deplacement du pion */
int pawnMove(Piece **board, Position from, Position to)
{
    Piece pawn = getPiece(board, from);
    Piece target = getPiece(board, to);
    int direction = 0;
    int startRow = 0;
    int rowsMoved = to.row - from.row;
    int columnGap = abs(to.column - from.column);
    Position middle;

    /* le sens de marche et la rangee de depart selon la couleur */
    if (pawn.color == WHITE) {
        direction = 1;
        startRow = 2;
    } else {
        direction = -1;
        startRow = 7;
    }

    /* avancer d'une case : meme colonne, case d'arrivee vide */
    if (columnGap == 0 && target.type == EMPTY && rowsMoved == direction) {
        return 1;
    }

    /* la case du milieu, celle que le pion traverse en avancant de deux cases */
    middle.column = from.column;
    middle.row = from.row + direction;

    /* avancer de deux cases : depuis la rangee de depart, case du milieu vide */
    if (columnGap == 0 && target.type == EMPTY && from.row == startRow
        && rowsMoved == 2 * direction && getPiece(board, middle).type == EMPTY) {
        return 1;
    }


    /* manger en diagonale : une colonne a cote, une case devant, piece sur la case */
    if (columnGap == 1 && rowsMoved == direction && target.type != EMPTY) {
        return 1;
    }

    return 0;
}
