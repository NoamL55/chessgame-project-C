#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "game.h"
#include "pawn.h"
#include "rook.h"
#include "knight.h"
#include "bishop.h"
#include "queen.h"
#include "king.h"

/* creation de la partie */
Game *createGame(void)
{
    Game *game = NULL;

    /* la boite Game : une seule structure */
    assert((game = (Game *)malloc(sizeof(Game))) != NULL);

    /* le plateau, les pieces de depart, et les Blancs commencent */
    game->board = createBoard();
    initBoard(game->board);
    game->player = WHITE;

    return game;
}

/* verification d'un coup */
int isValidMove(Game *game, Position from, Position to)
{
    Piece piece = getPiece(game->board, from);
    Piece target = getPiece(game->board, to);

    /* meme case : pas un coup */
    if (from.column == to.column && from.row == to.row) {
        return 0;
    }

    /* on ne mange pas sa propre piece */
    if (target.type != EMPTY && target.color == piece.color) {
        return 0;
    }

    /* la regle de deplacement propre a chaque piece */
    switch (piece.type) {
        case PAWN:
            return pawnMove(game->board, from, to);
        case ROOK:
            return rookMove(game->board, from, to);
        case KNIGHT:
            return knightMove(game->board, from, to);
        case BISHOP:
            return bishopMove(game->board, from, to);
        case QUEEN:
            return queenMove(game->board, from, to);
        case KING:
            return kingMove(game->board, from, to);
        default:
            return 0;
    }
}

/* deplacement d'une piece */
void movePiece(Game *game, Position from, Position to)
{
    game->board[to.row - 1][to.column - 'A'] = game->board[from.row - 1][from.column - 'A'];

    /* la case de depart devient vide */
    game->board[from.row - 1][from.column - 'A'].type = EMPTY;
    game->board[from.row - 1][from.column - 'A'].color = NONE;
}

/* un tour de jeu */
int playTurn(Game *game)
{
    Position from;
    Position to;
    Piece target;

    printf("Au tour des %s\n", (game->player == WHITE) ? "Blancs" : "Noirs");

    /* TODO 1 : lis la case de depart.
       printf("Position initiale (ex : E2, Q pour quitter) : ");
       scanf(" %c", &from.column);   (l'espace avant %c saute le retour a la ligne)
       Si from.column vaut 'Q' ou 'q' : return 0;  (on arrete la partie)
       scanf("%d", &from.row);
       Mets from.column en majuscule s'il est entre 'a' et 'h' :
       from.column = from.column - 'a' + 'A'; */


    /* TODO 2 : verifie la case de depart.
       Si !isOnBoard(from), ou si la piece de from n'est pas a toi
       (getPiece(game->board, from).color != game->player) :
       printf("Position invalide, pas de piece a vous ici\n\n"); return 1;
       (return 1 : la partie continue, le meme joueur rejoue.) */


    /* TODO 3 : lis la case d'arrivee, comme au TODO 1, avec to.
       printf("Position finale : "); */


    /* TODO 4 : verifie la case d'arrivee.
       Si !isOnBoard(to) ou !isValidMove(game, from, to) :
       printf("Cette piece ne peut pas aller ici\n\n"); return 1; */


    /* TODO 5 : joue le coup.
       - target = getPiece(game->board, to);   (avant de deplacer !)
       - movePiece(game, from, to);
       - printBoard(game->board);
       - si target.type == KING : printf("Les %s gagnent !\n", ...) et return 0;
         (Blancs si game->player == WHITE, sinon Noirs)
       - change de joueur : si game->player == WHITE, il devient BLACK, sinon WHITE. */

    (void)from;
    (void)to;
    (void)target;
    return 0;
}

/* la partie */
void playGame(Game *game)
{
    int running = 1;

    printBoard(game->board);

    /* un tour apres l'autre, jusqu'a ce que playTurn renvoie 0 */
    while (running)
        running = playTurn(game);
}
