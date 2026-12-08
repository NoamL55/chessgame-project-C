#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "chesslib.h"

Piece getPiece(Piece **board, Position position)
{
    return board[position.row - 1][position.column - 'A'];
}

int isOnBoard(Position position)
{
    return position.column >= 'A'
        && position.column <= 'H'
        && position.row >= 1
        && position.row <= BOARD_SIZE;
}

Piece **createBoard(void)
{
    Piece **board = NULL;
    int row;

    assert((board = (Piece **)malloc(BOARD_SIZE * sizeof(Piece *))) != NULL);

    for (row = 0; row < BOARD_SIZE; row++)
        assert((board[row] = (Piece *)calloc(BOARD_SIZE, sizeof(Piece))) != NULL);

    return board;
}

void initBoard(Piece **board)
{
    PieceType order[BOARD_SIZE] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    int column;

    for (column = 0; column < BOARD_SIZE; column++) {
        board[0][column].type = order[column];
        board[0][column].color = WHITE;

        board[1][column].type = PAWN;
        board[1][column].color = WHITE;

        board[6][column].type = PAWN;
        board[6][column].color = BLACK;

        board[7][column].type = order[column];
        board[7][column].color = BLACK;
    }
}

void printBoard(Piece **board)
{
    char code[3];
    int row;
    int column;

    printf("\n    A   B   C   D   E   F   G   H\n");
    printf("  +---+---+---+---+---+---+---+---+\n");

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
