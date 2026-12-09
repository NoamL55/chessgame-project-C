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

typedef struct Position Position;
struct Position {
    char column;
    int row;
};

Piece getPiece(Piece **board, Position position);

Piece **createBoard(void);

void initBoard(Piece **board);

int pawnMove(Piece **board, Position from, Position to);
int rookMove(Piece **board, Position from, Position to);
int knightMove(Piece **board, Position from, Position to);
int bishopMove(Piece **board, Position from, Position to);
int queenMove(Piece **board, Position from, Position to);
int kingMove(Piece **board, Position from, Position to);

/* ---------- Plugins ---------- */

#define MAX_PLUGINS 8
#define MAX_PIECE_TYPES (KING + 1 + MAX_PLUGINS)
#define MAX_PLUGIN_START (BOARD_SIZE * 2)

typedef const char *(*PluginNameFunc)(void);
typedef char (*PluginSymbolFunc)(void);
typedef int (*PluginMoveFunc)(Piece **board, Position from, Position to);
typedef int (*PluginStartFunc)(Position squares[], int max);
typedef void (*PluginSetupFunc)(Piece **board);

typedef struct Plugin Plugin;
struct Plugin {
    void *handle;
    const char *name;
    char symbol;
    PluginMoveFunc move;
    int startCount;
    Position start[MAX_PLUGIN_START];
};

int loadPlugin(const char *path);

void unloadPlugins(void);

int pluginCount(void);

int isPluginType(PieceType type);

const Plugin *getPlugin(PieceType type);

PieceType pluginType(int index);

void placePluginPieces(Piece **board);

void applyPluginSetups(Piece **board);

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

#define SQUARE_SIZE 80
#define WINDOW_SIZE (BOARD_SIZE * SQUARE_SIZE)

void playWindow(Game *game);

#endif
