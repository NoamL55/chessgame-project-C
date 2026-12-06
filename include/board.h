#ifndef BOARD_H
#define BOARD_H

#include "piece.h"

#define BOARD_SIZE 8

/* une case du plateau, comme on la lit sur l'echiquier : E4 */
typedef struct Position Position;
struct Position {
    char column;   /* 'A' a 'H' */
    int row;       /* 1 a 8 */
};

/* renvoie la piece qui est sur la case position */
Piece getPiece(Piece **board, Position position);

/* renvoie 1 si la case est sur le plateau (A a H, 1 a 8), sinon 0 */
int isOnBoard(Position position);

/* reserve la memoire du plateau : 8 lignes de 8 cases.
   Pas de free ici : il sera fait a la fin du main. */
Piece **createBoard(void);

/* pose toutes les pieces de la position de depart */
void initBoard(Piece **board);

/* affiche le plateau avec les lettres A a H et les chiffres 1 a 8 */
void printBoard(Piece **board);

#endif
