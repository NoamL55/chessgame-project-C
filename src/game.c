#include <stdlib.h>
#include <assert.h>
#include "game.h"
#include "moves.h"
#include "course.h"
#include "display.h"

/* creer la partie et le plateau */
Game *createGame(void)
{
    Game *game = NULL;
    int row;

    assert((game = (Game *)malloc(sizeof(Game))) != NULL);
    assert((game->board = (Piece **)malloc(BOARD_SIZE * sizeof(Piece *))) != NULL);
    for (row = 0; row < BOARD_SIZE; row++)
        assert((game->board[row] = (Piece *)calloc(BOARD_SIZE, sizeof(Piece))) != NULL);

    game->mode = MODE_MENU;
    game->message = NULL;
    game->over = 0;
    return game;
}

/* placer piece */
void placePiece(Piece **board, char column, int row, char type, char color)
{
    board[row - 1][column - 'A'].type = type;
    board[row - 1][column - 'A'].color = color;
    board[row - 1][column - 'A'].moved = 0;
}

/* depart */
void initBoard(Piece **board)
{
    char order[BOARD_SIZE] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    char column;
    int row;

    for (row = 1; row <= BOARD_SIZE; row++)
        for (column = 'A'; column <= 'H'; column++)
            placePiece(board, column, row, EMPTY, EMPTY);

    for (column = 'A'; column <= 'H'; column++) {
        placePiece(board, column, 1, order[column - 'A'], WHITE);
        placePiece(board, column, 2, PAWN, WHITE);
        placePiece(board, column, 7, PAWN, BLACK);
        placePiece(board, column, 8, order[column - 'A'], BLACK);
    }
}

/* lancer un mode : 1v1 ou une ouverture */
void startMode(Game *game, int mode)
{
    if (mode == MODE_MENU)
        return;

    initBoard(game->board);
    game->mode = mode;
    game->player = WHITE;
    game->hasSelection = 0;
    game->courseStep = 0;
}

/* verifier la case avec une piece du joueur */
int isPlayerPiece(Game *game, Position square)
{
    Piece piece = game->board[square.row - 1][square.column - 'A'];
    return piece.type != EMPTY && piece.color == game->player;
}

/* clic sur une case du plateau */
void clickBoard(Game *game, Position square)
{
    Piece target;

    /* clic sur une de ses pieces : on la selectionne */
    if (isPlayerPiece(game, square)) {
        game->selection = square;
        game->hasSelection = 1;
        return;
    }
    if (!game->hasSelection)
        return;

    game->hasSelection = 0;

    if (!isValidMove(game->board, game->selection, square)) {
        game->message = "Coup impossible";
        return;
    }
    if (game->mode != MODE_1V1 && !isCourseMove(game, game->selection, square)) {
        game->message = "Ce n'est pas le coup de l'ouverture";
        return;
    }

    target = game->board[square.row - 1][square.column - 'A'];
    movePiece(game->board, game->selection, square);
    game->player = (game->player == WHITE) ? BLACK : WHITE;

    /* le roi est mange : fin de la partie */
    if (target.type == KING) {
        game->message = (target.color == BLACK) ? "Les Blancs gagnent !" : "Les Noirs gagnent !";
        game->over = 1;
        return;
    }

    /* mode cours : coup suivant de l'ouverture */
    if (game->mode != MODE_1V1) {
        game->courseStep++;
        if (game->courseStep == COURSE_LENGTH) {
            game->message = "Ouverture terminee, bravo !";
            game->over = 1;
        }
    }
}

/* boucle du jeu */
void runGame(SDL_Window *window, SDL_Renderer *renderer, Game *game)
{
    SDL_Event event;
    int running = 1;

    while (running) {
        if (game->mode == MODE_MENU)
            drawMenu(renderer);
        else
            drawGame(renderer, game);

        /* pop up apres l'affichage, puis retour au menu si la partie est finie */
        if (game->message != NULL) {
            showPopup(window, game->message);
            game->message = NULL;
            if (game->over) {
                game->over = 0;
                game->mode = MODE_MENU;
                continue;
            }
        }

        SDL_WaitEvent(&event);
        if (event.type == SDL_QUIT)
            running = 0;
        else if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
            game->mode = MODE_MENU;
        else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            if (game->mode == MODE_MENU)
                startMode(game, menuChoice(event.button.x, event.button.y));
            else
                clickBoard(game, squareAt(event.button.x, event.button.y));
        }
    }
}
