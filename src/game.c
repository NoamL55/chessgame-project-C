#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "chesslib.h"

void addMove(Game *game, Position from, Position to)
{
    if (game->moveCount == game->moveCapacity) {
        game->moveCapacity = game->moveCapacity * 2;
        assert((game->moves = (Move *)realloc(game->moves, game->moveCapacity * sizeof(Move))) != NULL);
    }

    game->moves[game->moveCount].from = from;
    game->moves[game->moveCount].to = to;
    game->moves[game->moveCount].piece = getPiece(game->board, from);
    game->moveCount++;
}

int hasMoved(Game *game, Position square)
{
    int i;

    for (i = 0; i < game->moveCount; i++) {
        if ((game->moves[i].from.column == square.column && game->moves[i].from.row == square.row)
            || (game->moves[i].to.column == square.column && game->moves[i].to.row == square.row)) {
            return 1;
        }
    }

    return 0;
}

/* TODO roque : renvoie 1 si le coup from -> to est un roque permis, sinon 0 */
int isCastling(Game *game, Position from, Position to)
{
    (void)game;
    (void)from;
    (void)to;
    return 0;
}

Game *createGame(void)
{
    Game *game = NULL;

    assert((game = (Game *)malloc(sizeof(Game))) != NULL);

    game->board = createBoard();
    initBoard(game->board);
    game->player = WHITE;

    game->mode = MODE_VS;

    game->hasDoublePawn = 0;
    game->doublePawn.column = 'A';
    game->doublePawn.row = 1;

    game->moveCapacity = 100;
    game->moveCount = 0;
    assert((game->moves = (Move *)malloc(game->moveCapacity * sizeof(Move))) != NULL);

    return game;
}

int isEnPassant(Game *game, Position from, Position to)
{
    Piece piece = getPiece(game->board, from);
    int direction = 1;

    if (piece.color == BLACK) {
        direction = -1;
    }

    if (piece.type != PAWN || !game->hasDoublePawn) {
        return 0;
    }

    return game->doublePawn.row == from.row
        && abs(game->doublePawn.column - from.column) == 1
        && to.column == game->doublePawn.column
        && to.row == from.row + direction;
}

int pieceRule(Piece **board, Position from, Position to)
{
    switch (getPiece(board, from).type) {
        case PAWN:
            return pawnMove(board, from, to);
        case ROOK:
            return rookMove(board, from, to);
        case KNIGHT:
            return knightMove(board, from, to);
        case BISHOP:
            return bishopMove(board, from, to);
        case QUEEN:
            return queenMove(board, from, to);
        case KING:
            return kingMove(board, from, to);
        default:
            return 0;
    }
}

int isInCheck(Game *game, Color color)
{
    Position king;
    Position from;
    Piece piece;
    int row;
    int column;

    king.column = 'A';
    king.row = 1;

    for (row = 1; row <= BOARD_SIZE; row++) {
        for (column = 0; column < BOARD_SIZE; column++) {
            from.column = 'A' + column;
            from.row = row;
            piece = getPiece(game->board, from);
            if (piece.type == KING && piece.color == color) {
                king = from;
            }
        }
    }

    for (row = 1; row <= BOARD_SIZE; row++) {
        for (column = 0; column < BOARD_SIZE; column++) {
            from.column = 'A' + column;
            from.row = row;
            piece = getPiece(game->board, from);

            if (piece.type != EMPTY && piece.color != color
                && pieceRule(game->board, from, king) == 1) {
                return 1;
            }
        }
    }

    return 0;
}

int leavesKingInCheck(Game *game, Position from, Position to)
{
    Piece piece = getPiece(game->board, from);
    Piece target = getPiece(game->board, to);
    Piece taken = game->board[from.row - 1][to.column - 'A'];
    int passant = isEnPassant(game, from, to);
    int inCheck;

    game->board[to.row - 1][to.column - 'A'] = piece;
    game->board[from.row - 1][from.column - 'A'].type = EMPTY;
    game->board[from.row - 1][from.column - 'A'].color = NONE;

    if (passant) {
        game->board[from.row - 1][to.column - 'A'].type = EMPTY;
        game->board[from.row - 1][to.column - 'A'].color = NONE;
    }

    inCheck = isInCheck(game, piece.color);

    if (passant) {
        game->board[from.row - 1][to.column - 'A'] = taken;
    }
    game->board[to.row - 1][to.column - 'A'] = target;
    game->board[from.row - 1][from.column - 'A'] = piece;

    return inCheck;
}

int isValidMove(Game *game, Position from, Position to)
{
    Piece piece = getPiece(game->board, from);
    Piece target = getPiece(game->board, to);

    if (from.column == to.column && from.row == to.row) {
        return 0;
    }

    if (target.type != EMPTY && target.color == piece.color) {
        return 0;
    }

    if (!isEnPassant(game, from, to) && !isCastling(game, from, to)
        && pieceRule(game->board, from, to) == 0) {
        return 0;
    }

    if (leavesKingInCheck(game, from, to) == 1) {
        return 0;
    }

    return 1;
}

void movePiece(Game *game, Position from, Position to)
{
    Piece piece = game->board[from.row - 1][from.column - 'A'];
    addMove(game, from, to);

    if (isEnPassant(game, from, to)) {
        game->board[from.row - 1][to.column - 'A'].type = EMPTY;
        game->board[from.row - 1][to.column - 'A'].color = NONE;
    }

    if (piece.type == PAWN && abs(to.row - from.row) == 2) {
        game->hasDoublePawn = 1;
        game->doublePawn = to;
    } else {
        game->hasDoublePawn = 0;
    }

    game->board[to.row - 1][to.column - 'A'] = game->board[from.row - 1][from.column - 'A'];

    game->board[from.row - 1][from.column - 'A'].type = EMPTY;
    game->board[from.row - 1][from.column - 'A'].color = NONE;

    /* TODO roque (fin) : si le coup etait un roque, la tour saute de l'autre cote du roi */

    if (game->board[to.row - 1][to.column - 'A'].type == PAWN && (to.row == 8 || to.row == 1)) {
        game->board[to.row - 1][to.column - 'A'].type = QUEEN;
    }
}

int hasLegalMove(Game *game, Color color)
{
    Position from;
    Position to;
    int fromRow;
    int fromColumn;
    int toRow;
    int toColumn;

    for (fromRow = 1; fromRow <= BOARD_SIZE; fromRow++) {
        for (fromColumn = 0; fromColumn < BOARD_SIZE; fromColumn++) {
            from.column = 'A' + fromColumn;
            from.row = fromRow;

            if (getPiece(game->board, from).color != color) {
                continue;
            }

            for (toRow = 1; toRow <= BOARD_SIZE; toRow++) {
                for (toColumn = 0; toColumn < BOARD_SIZE; toColumn++) {
                    to.column = 'A' + toColumn;
                    to.row = toRow;

                    if (isValidMove(game, from, to) == 1) {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}

GameResult gameResult(Game *game)
{
    if (hasLegalMove(game, game->player) == 1) {
        return RESULT_NONE;
    }

    if (isInCheck(game, game->player) == 1) {
        return RESULT_CHECKMATE;
    }

    return RESULT_STALEMATE;
}

void resetGame(Game *game)
{
    int row;
    int column;

    for (row = 0; row < BOARD_SIZE; row++) {
        for (column = 0; column < BOARD_SIZE; column++) {
            game->board[row][column].type = EMPTY;
            game->board[row][column].color = NONE;
        }
    }

    initBoard(game->board);
    game->player = WHITE;
    game->hasDoublePawn = 0;
    game->moveCount = 0;
}

int playTurn(Game *game)
{
    Position from;
    Position to;
    Piece target;

    printf("Au tour des %s\n", (game->player == WHITE) ? "Blancs" : "Noirs");

    (void)from;
    (void)to;
    (void)target;
    return 0;
}

void playGame(Game *game)
{
    int running = 1;

    printBoard(game->board);

    while (running)
        running = playTurn(game);
}
