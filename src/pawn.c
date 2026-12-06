#include <stdlib.h>
#include "pawn.h"

/* deplacement du pion */
int pawnMove(Piece **board, Position from, Position to)
{
    Piece pawn = getPiece(board, from);
    Piece target = getPiece(board, to);
    int direction = 0;
    int startRow = 0;
    int rowsMoved = to.row - from.row;
    int columnGap = abs(to.column - from.column);

    /* TODO 1 : le sens de marche et la rangee de depart.
       Les blancs montent : direction = 1, startRow = 2.
       Les noirs descendent : direction = -1, startRow = 7.
       Utilise un if sur pawn.color. */


    /* TODO 2 : avancer d'une case.
       Si columnGap == 0 (meme colonne) ET target.type == EMPTY (case vide)
       ET rowsMoved == direction : return 1; */


    /* TODO 3 : avancer de deux cases, seulement depuis la rangee de depart.
       Si columnGap == 0 ET target.type == EMPTY ET from.row == startRow
       ET rowsMoved == 2 * direction ET la case du milieu est vide : return 1;
       La case du milieu : getPiece(board, p).type == EMPTY avec p une Position
       de meme colonne que from et de rangee from.row + direction.
       (Il te faut une variable Position : declare-la tout en haut.) */


    /* TODO 4 : manger en diagonale.
       Si columnGap == 1 ET rowsMoved == direction ET target.type != EMPTY :
       return 1; */

    (void)pawn;
    (void)target;
    (void)direction;
    (void)startRow;
    (void)rowsMoved;
    (void)columnGap;
    return 0;
}
