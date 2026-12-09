#ifndef CHESSLIB_H
#define CHESSLIB_H

#include <SDL2/SDL.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    PAWN,
    ROOK,
    KNIGHT,
    BISHOP,
    QUEEN,
    KING
} PieceType;

typedef enum {
    NONE,
    WHITE,
    BLACK
} Color;

typedef struct Piece Piece;
struct Piece {
    PieceType type;
    Color color;
};

void pieceCode(Piece piece, char code[3]);

typedef struct Position Position;
struct Position {
    char column;
    int row;
};

Piece getPiece(Piece **board, Position position);

int isOnBoard(Position position);

Piece **createBoard(void);

void initBoard(Piece **board);

void printBoard(Piece **board);

int pawnMove(Piece **board, Position from, Position to);
int rookMove(Piece **board, Position from, Position to);
int knightMove(Piece **board, Position from, Position to);
int bishopMove(Piece **board, Position from, Position to);
int queenMove(Piece **board, Position from, Position to);
int kingMove(Piece **board, Position from, Position to);

typedef enum {
    MODE_QUIT,
    MODE_VS,
    MODE_IA1,
    MODE_IA2
} GameMode;

typedef enum {
    RESULT_NONE,
    RESULT_CHECKMATE,
    RESULT_STALEMATE
} GameResult;

typedef struct Move Move;
struct Move {
    Position from;
    Position to;
    Piece piece;
};

typedef struct Game Game;
struct Game {
    Piece **board;
    Color player;
    GameMode mode;
    int hasDoublePawn;
    Position doublePawn;
    Move *moves;
    int moveCount;
    int moveCapacity;
};

Game *createGame(void);

int pieceRule(Piece **board, Position from, Position to);

int isInCheck(Game *game, Color color);

int leavesKingInCheck(Game *game, Position from, Position to);

void addMove(Game *game, Position from, Position to);

int hasMoved(Game *game, Position square);

int isCastling(Game *game, Position from, Position to);

int isEnPassant(Game *game, Position from, Position to);

int isValidMove(Game *game, Position from, Position to);

void movePiece(Game *game, Position from, Position to);

int hasLegalMove(Game *game, Color color);

GameResult gameResult(Game *game);

void resetGame(Game *game);

int playTurn(Game *game);

void playGame(Game *game);

#define SQUARE_SIZE 80
#define WINDOW_SIZE (BOARD_SIZE * SQUARE_SIZE)

GameMode showMenu(SDL_Renderer *renderer);

void drawEndScreen(SDL_Renderer *renderer, Game *game, GameResult result);

int endButtonAt(int x, int y);

void playWindow(Game *game);

#endif
