#ifndef PIECE_H
#define PIECE_H

/* ------------------------------------------------------------
   Une enum donne des NOMS a des nombres.
   Le premier nom vaut 0, le suivant 1, le suivant 2, etc.

   Exemple (ce n'est PAS la reponse) :

       typedef enum {
           LUNDI,        vaut 0
           MARDI,        vaut 1
           MERCREDI      vaut 2
       } Day;

   Ensuite, on ecrit : Day today = MARDI;
   ------------------------------------------------------------ */

/* type de piece */
typedef enum {
    EMPTY,
    PAWN,
    ROOK,
    KNIGHT,
    BISHOP,
    QUEEN,
    KING
} PieceType;


/* couleur */
typedef enum {
    NONE,
    WHITE,
    BLACK
} Color;


/* une piece : une case du plateau en contient une */
typedef struct Piece Piece;
struct Piece {
    PieceType type;
    Color color;
};


/* ecrit dans code les 2 lettres de la piece, ex : "PB" pour pion blanc.
   code est un tableau de 3 char : 2 lettres + le \0 de fin de texte. */
void pieceCode(Piece piece, char code[3]);

#endif
