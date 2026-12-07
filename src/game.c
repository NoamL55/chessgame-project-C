#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "chesslib.h"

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

    /* deux joueurs par defaut : le vrai mode est choisi dans le menu */
    game->mode = MODE_VS;

    /* au depart, aucun pion ne vient de faire deux cases */
    game->hasDoublePawn = 0;
    game->doublePawn.column = 'A';
    game->doublePawn.row = 1;

    return game;
}

/* prise en passant : un pion prend en diagonale le pion adverse qui vient de
   faire deux cases, et arrive sur la case que ce pion a traversee */
int isEnPassant(Game *game, Position from, Position to)
{
    Piece piece = getPiece(game->board, from);
    int direction = 1;

    if (piece.color == BLACK) {
        direction = -1;
    }

    /* il faut un pion, et un pion adverse qui vient de faire deux cases */
    if (piece.type != PAWN || !game->hasDoublePawn) {
        return 0;
    }

    /* le pion adverse est a cote du notre, et on arrive derriere lui */
    return game->doublePawn.row == from.row
        && abs(game->doublePawn.column - from.column) == 1
        && to.column == game->doublePawn.column
        && to.row == from.row + direction;
}

/* la regle de deplacement propre a la piece qui est sur la case from */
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

/* le roi de cette couleur est-il attaque ? */
int isInCheck(Game *game, Color color)
{
    Position king;
    Position from;
    Piece piece;
    int row;
    int column;

    king.column = 'A';
    king.row = 1;

    /* on cherche la case du roi de cette couleur */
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

    /* on regarde chaque piece : peut-elle aller sur la case du roi ? */
    for (row = 1; row <= BOARD_SIZE; row++) {
        for (column = 0; column < BOARD_SIZE; column++) {
            from.column = 'A' + column;
            from.row = row;
            piece = getPiece(game->board, from);

            /* une piece adverse qui peut aller sur la case du roi : echec */
            if (piece.type != EMPTY && piece.color != color
                && pieceRule(game->board, from, king) == 1) {
                return 1;
            }
        }
    }

    return 0;
}

/* joue le coup pour de faux, regarde si notre roi est attaque, puis remet le
   plateau comme avant. Renvoie 1 si le roi est attaque, sinon 0. */
int leavesKingInCheck(Game *game, Position from, Position to)
{
    Piece piece = getPiece(game->board, from);
    Piece target = getPiece(game->board, to);
    Piece taken = game->board[from.row - 1][to.column - 'A'];
    int passant = isEnPassant(game, from, to);
    int inCheck;

    /* on joue le coup : la piece arrive en to, from se vide */
    game->board[to.row - 1][to.column - 'A'] = piece;
    game->board[from.row - 1][from.column - 'A'].type = EMPTY;
    game->board[from.row - 1][from.column - 'A'].color = NONE;

    /* prise en passant : le pion pris disparait aussi */
    if (passant) {
        game->board[from.row - 1][to.column - 'A'].type = EMPTY;
        game->board[from.row - 1][to.column - 'A'].color = NONE;
    }

    inCheck = isInCheck(game, piece.color);

    /* on remet tout comme avant */
    if (passant) {
        game->board[from.row - 1][to.column - 'A'] = taken;
    }
    game->board[to.row - 1][to.column - 'A'] = target;
    game->board[from.row - 1][from.column - 'A'] = piece;

    return inCheck;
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

    /* TODO roque : a faire (le roi et la tour n'ont jamais bouge, les cases entre
       eux sont vides, le roi n'est pas en echec et ne traverse pas une case attaquee) */

    /* il faut la regle de la piece, ou une prise en passant (permise meme
       si la case d'arrivee est vide) */
    if (!isEnPassant(game, from, to) && pieceRule(game->board, from, to) == 0) {
        return 0;
    }

    /* un coup qui laisse notre roi en echec est interdit : cela couvre l'echec,
       les pieces clouees, et les deux rois cote a cote */
    if (leavesKingInCheck(game, from, to) == 1) {
        return 0;
    }

    return 1;
}

/* deplacement d'une piece */
void movePiece(Game *game, Position from, Position to)
{
    Piece piece = game->board[from.row - 1][from.column - 'A'];

    /* prise en passant : le pion pris est a cote du notre, pas sur la case d'arrivee */
    if (isEnPassant(game, from, to)) {
        game->board[from.row - 1][to.column - 'A'].type = EMPTY;
        game->board[from.row - 1][to.column - 'A'].color = NONE;
    }

    /* on retient un pion qui avance de deux cases : il peut etre pris en passant
       au coup suivant seulement, donc tout autre coup efface cette memoire */
    if (piece.type == PAWN && abs(to.row - from.row) == 2) {
        game->hasDoublePawn = 1;
        game->doublePawn = to;
    } else {
        game->hasDoublePawn = 0;
    }

    game->board[to.row - 1][to.column - 'A'] = game->board[from.row - 1][from.column - 'A'];

    /* la case de depart devient vide */
    game->board[from.row - 1][from.column - 'A'].type = EMPTY;
    game->board[from.row - 1][from.column - 'A'].color = NONE;

    /* promotion : un pion qui arrive sur la derniere rangee devient une dame */
    if (game->board[to.row - 1][to.column - 'A'].type == PAWN && (to.row == 8 || to.row == 1)) {
        game->board[to.row - 1][to.column - 'A'].type = QUEEN;
    }
}

/* le joueur color a-t-il au moins un coup permis ?
   On essaie chacune de ses pieces vers chacune des 64 cases. */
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

            /* seulement les pieces de ce joueur */
            if (getPiece(game->board, from).color != color) {
                continue;
            }

            for (toRow = 1; toRow <= BOARD_SIZE; toRow++) {
                for (toColumn = 0; toColumn < BOARD_SIZE; toColumn++) {
                    to.column = 'A' + toColumn;
                    to.row = toRow;

                    /* un seul coup permis suffit : on s'arrete tout de suite */
                    if (isValidMove(game, from, to) == 1) {
                        return 1;
                    }
                }
            }
        }
    }

    /* aucune piece ne peut bouger */
    return 0;
}

/* fin de partie ? On regarde le joueur dont c'est le tour. */
GameResult gameResult(Game *game)
{
    /* il peut jouer : la partie continue */
    if (hasLegalMove(game, game->player) == 1) {
        return RESULT_NONE;
    }

    /* il ne peut pas jouer et son roi est attaque : echec et mat */
    if (isInCheck(game, game->player) == 1) {
        return RESULT_CHECKMATE;
    }

    /* il ne peut pas jouer mais son roi n'est pas attaque : pat */
    return RESULT_STALEMATE;
}

/* nouvelle partie, sans refaire de malloc : on reutilise le meme plateau */
void resetGame(Game *game)
{
    int row;
    int column;

    /* on vide toutes les cases : il peut rester des pieces au milieu */
    for (row = 0; row < BOARD_SIZE; row++) {
        for (column = 0; column < BOARD_SIZE; column++) {
            game->board[row][column].type = EMPTY;
            game->board[row][column].color = NONE;
        }
    }

    initBoard(game->board);
    game->player = WHITE;
    game->hasDoublePawn = 0;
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
