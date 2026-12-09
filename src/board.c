#include <stdlib.h>
#include <assert.h>
#include "chesslib.h"

Piece getPiece(Piece **board, Position position)
{
    return board[position.row - 1][position.column - 'A'];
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
    placePluginPieces(board);
    applyPluginSetups(board);
}
