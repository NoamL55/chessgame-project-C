#include <SDL2/SDL2_gfxPrimitives.h>
#include "display.h"
#include "moves.h"
#include "course.h"

#define BUTTON_X 160
#define BUTTON_WIDTH 400
#define BUTTON_HEIGHT 80
#define FIRST_BUTTON_Y 250
#define BUTTON_GAP 120

/* largeur d'un texte : chaque lettre fait 8 pixels */
int textWidth(const char *text)
{
    int length = 0;

    while (text[length] != '\0')
        length++;
    return length * 8;
}

/* texte centre dans un rectangle */
void drawText(SDL_Renderer *renderer, int x, int y, int width, int height,
              const char *text, Uint8 red, Uint8 green, Uint8 blue)
{
    stringRGBA(renderer, x + (width - textWidth(text)) / 2, y + (height - 8) / 2,
               text, red, green, blue, 255);
}

/* nom des pieces */
const char *pieceName(char type)
{
    switch (type) {
        case PAWN:   return "Pion";
        case ROOK:   return "Tour";
        case KNIGHT: return "Cavalier";
        case BISHOP: return "Fou";
        case QUEEN:  return "Dame";
        case KING:   return "Roi";
        default:     return "";
    }
}

/* un bouton du menu */
void drawButton(SDL_Renderer *renderer, int number, const char *text)
{
    int y = FIRST_BUTTON_Y + number * BUTTON_GAP;

    boxRGBA(renderer, BUTTON_X, y, BUTTON_X + BUTTON_WIDTH, y + BUTTON_HEIGHT, 255, 140, 0, 255);
    drawText(renderer, BUTTON_X, y, BUTTON_WIDTH, BUTTON_HEIGHT, text, 0, 0, 0);
}

/* affichage du menu */
void drawMenu(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 128, 0, 128, 255);
    SDL_RenderClear(renderer);

    drawText(renderer, 0, 120, WINDOW_SIZE, 20, "ECHECS", 255, 255, 255);
    drawText(renderer, 0, 160, WINDOW_SIZE, 20, "Choisis ton mode", 255, 255, 255);

    drawButton(renderer, 0, "Echecs 1v1");
    drawButton(renderer, 1, "Cours : gambit dame refuse");
    drawButton(renderer, 2, "Cours : Caro-Kann");

    SDL_RenderPresent(renderer);
}

/* mode choisi selon le clic dans le menu */
int menuChoice(int x, int y)
{
    int number;

    if (x < BUTTON_X || x > BUTTON_X + BUTTON_WIDTH)
        return MODE_MENU;

    for (number = 0; number < 3; number++) {
        int top = FIRST_BUTTON_Y + number * BUTTON_GAP;
        if (y >= top && y <= top + BUTTON_HEIGHT)
            return MODE_1V1 + number;
    }
    return MODE_MENU;
}

/* une piece : un carre avec son nom ecrit dessus */
void drawPiece(SDL_Renderer *renderer, Piece piece, int x, int y)
{
    if (piece.type == EMPTY)
        return;

    if (piece.color == WHITE) {
        boxRGBA(renderer, x + 12, y + 12, x + 77, y + 77, 255, 255, 255, 255);
        drawText(renderer, x, y, SQUARE_SIZE, SQUARE_SIZE, pieceName(piece.type), 0, 0, 0);
    } else {
        boxRGBA(renderer, x + 12, y + 12, x + 77, y + 77, 0, 0, 0, 255);
        drawText(renderer, x, y, SQUARE_SIZE, SQUARE_SIZE, pieceName(piece.type), 255, 255, 255);
    }
}

/* affichage du plateau, des pieces et des petits carres */
void drawGame(SDL_Renderer *renderer, Game *game)
{
    Position square;
    Position expectedFrom;
    Position expectedTo;
    int x;
    int y;

    for (square.row = BOARD_SIZE; square.row >= 1; square.row--) {
        for (square.column = 'A'; square.column <= 'H'; square.column++) {
            x = (square.column - 'A') * SQUARE_SIZE;
            y = (BOARD_SIZE - square.row) * SQUARE_SIZE;

            /* cases violettes et oranges */
            if ((square.row + square.column) % 2 == 0)
                boxRGBA(renderer, x, y, x + SQUARE_SIZE, y + SQUARE_SIZE, 128, 0, 128, 255);
            else
                boxRGBA(renderer, x, y, x + SQUARE_SIZE, y + SQUARE_SIZE, 255, 140, 0, 255);

            drawPiece(renderer, game->board[square.row - 1][square.column - 'A'], x, y);
        }
    }

    /* mode cours : petit carre bleu sur la piece a jouer */
    if (game->mode != MODE_1V1) {
        courseMove(game, &expectedFrom, &expectedTo);
        x = (expectedFrom.column - 'A') * SQUARE_SIZE;
        y = (BOARD_SIZE - expectedFrom.row) * SQUARE_SIZE;
        boxRGBA(renderer, x + 2, y + 2, x + 12, y + 12, 0, 0, 255, 255);
    }

    /* piece selectionnee : cadre jaune, et petits carres verts sur les cases possibles */
    if (game->hasSelection) {
        x = (game->selection.column - 'A') * SQUARE_SIZE;
        y = (BOARD_SIZE - game->selection.row) * SQUARE_SIZE;
        rectangleRGBA(renderer, x, y, x + SQUARE_SIZE - 1, y + SQUARE_SIZE - 1, 255, 255, 0, 255);
        rectangleRGBA(renderer, x + 1, y + 1, x + SQUARE_SIZE - 2, y + SQUARE_SIZE - 2, 255, 255, 0, 255);

        for (square.row = 1; square.row <= BOARD_SIZE; square.row++) {
            for (square.column = 'A'; square.column <= 'H'; square.column++) {
                if (!isValidMove(game->board, game->selection, square))
                    continue;
                if (game->mode != MODE_1V1 && !isCourseMove(game, game->selection, square))
                    continue;

                x = (square.column - 'A') * SQUARE_SIZE;
                y = (BOARD_SIZE - square.row) * SQUARE_SIZE;
                boxRGBA(renderer, x + 37, y + 58, x + 53, y + 74, 0, 200, 0, 255);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

/* case du plateau sous la souris */
Position squareAt(int x, int y)
{
    Position square;

    square.column = 'A' + x / SQUARE_SIZE;
    square.row = BOARD_SIZE - y / SQUARE_SIZE;
    return square;
}

/* pop up */
void showPopup(SDL_Window *window, const char *text)
{
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Echecs", text, window);
}
