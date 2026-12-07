#ifndef CHESSLIB_H
#define CHESSLIB_H

#define BOARD_SIZE 8

/* ---------- pieces ---------- */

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

/* ---------- plateau ---------- */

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

/* ---------- regles des pieces ---------- */

/* chaque fonction renvoie 1 si la piece peut aller de from a to, sinon 0 */
int pawnMove(Piece **board, Position from, Position to);
int rookMove(Piece **board, Position from, Position to);
int knightMove(Piece **board, Position from, Position to);
int bishopMove(Piece **board, Position from, Position to);
int queenMove(Piece **board, Position from, Position to);
int kingMove(Piece **board, Position from, Position to);

/* ---------- partie ---------- */

/* mode de jeu choisi dans le menu.
   MODE_QUIT : on a ferme la fenetre du menu sans choisir. */
typedef enum {
    MODE_QUIT,
    MODE_VS,       /* deux joueurs sur le meme ordinateur */
    MODE_IA1,      /* contre l'ordinateur, niveau 1 */
    MODE_IA2       /* contre l'ordinateur, niveau 2 */
} GameMode;

/* etat de la partie apres un coup */
typedef enum {
    RESULT_NONE,        /* la partie continue */
    RESULT_CHECKMATE,   /* echec et mat : le joueur qui vient de jouer gagne */
    RESULT_STALEMATE    /* pat : match nul */
} GameResult;

/* toute la partie : le plateau et le joueur dont c'est le tour */
typedef struct Game Game;
struct Game {
    Piece **board;
    Color player;
    GameMode mode;          /* le mode choisi dans le menu */
    int hasDoublePawn;      /* 1 si le dernier coup etait un pion de deux cases */
    Position doublePawn;    /* ce pion : il peut etre pris en passant */
};

/* cree la partie : reserve la memoire, place les pieces, les Blancs commencent */
Game *createGame(void);

/* renvoie 1 si la piece de from peut aller en to d'apres sa propre regle
   (sans verifier le roi ni les couleurs), sinon 0 */
int pieceRule(Piece **board, Position from, Position to);

/* renvoie 1 si le roi de cette couleur est attaque, sinon 0 */
int isInCheck(Game *game, Color color);

/* joue le coup pour de faux : renvoie 1 si notre roi serait alors attaque,
   sinon 0. Le plateau est remis comme avant. */
int leavesKingInCheck(Game *game, Position from, Position to);

/* renvoie 1 si le coup de from a to est une prise en passant, sinon 0 */
int isEnPassant(Game *game, Position from, Position to);

/* renvoie 1 si le coup de from a to est permis, sinon 0 */
int isValidMove(Game *game, Position from, Position to);

/* deplace la piece de from a to, et vide la case from */
void movePiece(Game *game, Position from, Position to);

/* renvoie 1 si le joueur color a au moins un coup permis, sinon 0 */
int hasLegalMove(Game *game, Color color);

/* regarde si le joueur dont c'est le tour est mat, pat, ou peut jouer */
GameResult gameResult(Game *game);

/* remet la partie au depart : plateau vide puis pieces de depart, Blancs */
void resetGame(Game *game);

/* un tour de jeu : renvoie 1 pour continuer, 0 pour arreter la partie */
int playTurn(Game *game);

/* la partie : affiche le plateau, puis rejoue des tours jusqu'a la fin */
void playGame(Game *game);

/* ---------- fenetre SDL ---------- */

#define SQUARE_SIZE 80
#define WINDOW_SIZE (BOARD_SIZE * SQUARE_SIZE)

/* affiche le menu dans la fenetre et attend un clic sur un bouton.
Renvoie le mode choisi, ou MODE_QUIT si on ferme la fenetre. */
struct SDL_Renderer;
GameMode showMenu(struct SDL_Renderer *renderer);

/* dessine l'ecran de fin par-dessus le plateau : le resultat, et les
boutons MENU et QUITTER. hovered : le bouton sous la souris (-1 si aucun) */
void drawEndScreen(struct SDL_Renderer *renderer, Game *game, GameResult result, int hovered);

/* renvoie le bouton de l'ecran de fin sous le point (x, y) :
0 pour MENU, 1 pour QUITTER, -1 si aucun */
int endButtonAt(int x, int y);

/* ouvre la fenetre, dessine le plateau, gere les clics jusqu'a la fermeture */
void playWindow(Game *game);

#endif
