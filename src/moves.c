#include <stdlib.h>
#include "moves.h"
#include "pawn.h"
#include "rook.h"
#include "knight.h"
#include "bishop.h"
#include "queen.h"
#include "king.h"

/* verif deplacement selon la piece */
int isValidMove(Piece **board, Position from, Position to)
{
    Piece piece = board[from.row - 1][from.column - 'A'];
    Piece target = board[to.row - 1][to.column - 'A'];

    if (from.row == to.row && from.column == to.column)
        return 0;
    if (target.type != EMPTY && target.color == piece.color)
        return 0;

    switch (piece.type) {
        case PAWN:   return pawnMove(board, from, to);
        case ROOK:   return rookMove(board, from, to);
        case KNIGHT: return knightMove(from, to);
        case BISHOP: return bishopMove(board, from, to);
        case QUEEN:  return queenMove(board, from, to);
        case KING:   return kingMove(board, from, to);
        default:     return 0;
    }
}

/* pose la piece sur la case d'arrivee et vide la case de depart */
void transferPiece(Piece **board, Position from, Position to)
{
    board[to.row - 1][to.column - 'A'] = board[from.row - 1][from.column - 'A'];
    board[to.row - 1][to.column - 'A'].moved = 1;

    board[from.row - 1][from.column - 'A'].type = EMPTY;
    board[from.row - 1][from.column - 'A'].color = EMPTY;
    board[from.row - 1][from.column - 'A'].moved = 0;
}

/* deplace la piece (avec roque et promotion) */
void movePiece(Piece **board, Position from, Position to)
{
    Piece piece = board[from.row - 1][from.column - 'A'];
    Position rookFrom;
    Position rookTo;

    /* roque : la tour passe de l'autre cote du roi */
    if (piece.type == KING && abs(to.column - from.column) == 2) {
        rookFrom.row = from.row;
        rookTo.row = from.row;
        rookFrom.column = (to.column > from.column) ? 'H' : 'A';
        rookTo.column = (to.column > from.column) ? 'F' : 'D';
        transferPiece(board, rookFrom, rookTo);
    }

    transferPiece(board, from, to);

    /* promotion : le pion arrive au bout et devient une dame */
    if (piece.type == PAWN && (to.row == BOARD_SIZE || to.row == 1))
        board[to.row - 1][to.column - 'A'].type = QUEEN;
}
