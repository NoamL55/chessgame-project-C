#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include "chesslib.h"

#define MENU_BUTTONS 4
#define BUTTON_WIDTH 360
#define BUTTON_HEIGHT 70
#define BUTTON_X ((WINDOW_SIZE - BUTTON_WIDTH) / 2)
#define BUTTON_FIRST_Y 230
#define BUTTON_GAP 95

static void drawText(SDL_Renderer *renderer, const char *text, int centerX, int y, int r, int g, int b)
{
    int width = (int)strlen(text) * 8;

    stringRGBA(renderer, centerX - width / 2, y, text, r, g, b, 255);
}

static int buttonAt(int x, int y)
{
    int i;
    int top;

    for (i = 0; i < MENU_BUTTONS; i++) {
        top = BUTTON_FIRST_Y + i * BUTTON_GAP;
        if (x >= BUTTON_X && x <= BUTTON_X + BUTTON_WIDTH
            && y >= top && y <= top + BUTTON_HEIGHT) {
            return i;
        }
    }
    return -1;
}

static void drawMenu(SDL_Renderer *renderer)
{
    const char *labels[MENU_BUTTONS] = {"2 JOUEURS", "IA NIVEAU 1", "IA NIVEAU 2", "QUITTER"};
    int i;
    int top;

    boxRGBA(renderer, 0, 0, WINDOW_SIZE, WINDOW_SIZE, 245, 222, 179, 255);

    drawText(renderer, "ECHECS", WINDOW_SIZE / 2, 100, 139, 69, 19);
    drawText(renderer, "Choisissez un mode de jeu", WINDOW_SIZE / 2, 170, 60, 30, 10);

    for (i = 0; i < MENU_BUTTONS; i++) {
        top = BUTTON_FIRST_Y + i * BUTTON_GAP;
        boxRGBA(renderer, BUTTON_X, top, BUTTON_X + BUTTON_WIDTH, top + BUTTON_HEIGHT, 139, 69, 19, 255);
        drawText(renderer, labels[i], WINDOW_SIZE / 2, top + (BUTTON_HEIGHT - 8) / 2, 255, 255, 255);
    }

    SDL_RenderPresent(renderer);
}

GameMode showMenu(SDL_Renderer *renderer)
{
    GameMode modes[MENU_BUTTONS] = {MODE_VS, MODE_IA1, MODE_IA2, MODE_QUIT};
    SDL_Event event;
    int clicked;

    while (1) {
        drawMenu(renderer);
        SDL_WaitEvent(&event);

        if (event.type == SDL_QUIT) {
            return MODE_QUIT;
        }
        if (event.type == SDL_MOUSEBUTTONDOWN) {
            clicked = buttonAt(event.button.x, event.button.y);
            if (clicked != -1) {
                return modes[clicked];
            }
        }
    }
}

#define END_X 80
#define END_Y 160
#define END_WIDTH 480
#define END_HEIGHT 320

#define END_BUTTON_WIDTH 180
#define END_BUTTON_HEIGHT 60
#define END_BUTTON_Y 380
#define END_BUTTON_GAP 40
#define END_BUTTON_FIRST_X ((WINDOW_SIZE - 2 * END_BUTTON_WIDTH - END_BUTTON_GAP) / 2)

int endButtonAt(int x, int y)
{
    int i;
    int left;

    for (i = 0; i < 2; i++) {
        left = END_BUTTON_FIRST_X + i * (END_BUTTON_WIDTH + END_BUTTON_GAP);
        if (x >= left && x <= left + END_BUTTON_WIDTH
            && y >= END_BUTTON_Y && y <= END_BUTTON_Y + END_BUTTON_HEIGHT) {
            return i;
        }
    }
    return -1;
}

void drawEndScreen(SDL_Renderer *renderer, Game *game, GameResult result)
{
    const char *labels[2] = {"MENU", "QUITTER"};
    int i;
    int left;

    boxRGBA(renderer, 0, 0, WINDOW_SIZE, WINDOW_SIZE, 0, 0, 0, 150);

    boxRGBA(renderer, END_X, END_Y, END_X + END_WIDTH, END_Y + END_HEIGHT, 245, 222, 179, 255);

    if (result == RESULT_CHECKMATE) {
        drawText(renderer, "ECHEC ET MAT", WINDOW_SIZE / 2, END_Y + 50, 139, 69, 19);

        if (game->player == WHITE) {
            drawText(renderer, "Les Noirs gagnent !", WINDOW_SIZE / 2, END_Y + 130, 60, 30, 10);
        } else {
            drawText(renderer, "Les Blancs gagnent !", WINDOW_SIZE / 2, END_Y + 130, 60, 30, 10);
        }
    } else {
        drawText(renderer, "PAT", WINDOW_SIZE / 2, END_Y + 50, 139, 69, 19);
        drawText(renderer, "Match nul", WINDOW_SIZE / 2, END_Y + 130, 60, 30, 10);
    }

    for (i = 0; i < 2; i++) {
        left = END_BUTTON_FIRST_X + i * (END_BUTTON_WIDTH + END_BUTTON_GAP);
        boxRGBA(renderer, left, END_BUTTON_Y, left + END_BUTTON_WIDTH, END_BUTTON_Y + END_BUTTON_HEIGHT, 139, 69, 19, 255);
        drawText(renderer, labels[i], left + END_BUTTON_WIDTH / 2, END_BUTTON_Y + (END_BUTTON_HEIGHT - 8) / 2, 255, 255, 255);
    }
}
