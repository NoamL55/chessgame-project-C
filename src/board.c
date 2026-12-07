#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "chesslib.h"

/* piece d'une case */
Piece getPiece(Piece **board, Position position)
{
    /* le plateau commence a 0 : la rangee 1 est la ligne 0, 'A' est la colonne 0 */
    return board[position.row - 1][position.column - 'A'];
}

/* case sur le plateau ? */
int isOnBoard(Position position)
{
    /* la lettre entre 'A' et 'H' ET le chiffre entre 1 et 8 */
    return position.column >= 'A'
        && position.column <= 'H'
        && position.row >= 1
        && position.row <= BOARD_SIZE;
}

/* creation du plateau */
Piece **createBoard(void)
{
    Piece **board = NULL;
    int row;

    /* le tableau des 8 lignes : un tableau de pointeurs vers des lignes */
    assert((board = (Piece **)malloc(BOARD_SIZE * sizeof(Piece *))) != NULL);


    /* les 8 cases de chaque ligne : calloc met tout a 0, donc EMPTY */
    for (row = 0; row < BOARD_SIZE; row++)
        assert((board[row] = (Piece *)calloc(BOARD_SIZE, sizeof(Piece))) != NULL);

    return board;
}

/* position de depart */
void initBoard(Piece **board)
{
    /* L'ordre des pieces sur la premiere rangee, de A a H. */
    PieceType order[BOARD_SIZE] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    int column;

    for (column = 0; column < BOARD_SIZE; column++) {
        /* premiere rangee blanche */
        board[0][column].type = order[column];
        board[0][column].color = WHITE;

        /* pions blancs */
        board[1][column].type = PAWN;
        board[1][column].color = WHITE;

        /* pions noirs */
        board[6][column].type = PAWN;
        board[6][column].color = BLACK;

        /* derniere rangee noire */
        board[7][column].type = order[column];
        board[7][column].color = BLACK;
    }
}

/* affichage du plateau */
void printBoard(Piece **board)
{
    char code[3];
    int row;
    int column;

    printf("\n    A   B   C   D   E   F   G   H\n");
    printf("  +---+---+---+---+---+---+---+---+\n");

    /* on descend de la rangee 8 a la rangee 1 : la rangee 8 est en haut */
    for (row = BOARD_SIZE - 1; row >= 0; row--) {
        printf("%d ", row + 1);
        for (column = 0; column < BOARD_SIZE; column++) {
            pieceCode(board[row][column], code);
            printf("|%s ", code);
        }
        printf("|\n");
        printf("  +---+---+---+---+---+---+---+---+\n");
    }
}
