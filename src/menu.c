#include <stdio.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include "chesslib.h"

/* les boutons du menu : tous la meme taille, centres, les uns sous les autres */
#define MENU_BUTTONS 4
#define BUTTON_WIDTH 360
#define BUTTON_HEIGHT 70
#define BUTTON_X ((WINDOW_SIZE - BUTTON_WIDTH) / 2)
#define BUTTON_FIRST_Y 230
#define BUTTON_GAP 95

/* ecrit un texte centre horizontalement sur centerX.
   La police de SDL2_gfx fait 8 x 8 pixels : on agrandit tout le dessin
   avec SDL_RenderSetScale, puis on remet l'echelle normale. */
static void drawText(SDL_Renderer *renderer, const char *text, int centerX, int y, int scale, Uint8 r, Uint8 g, Uint8 b)
{
    int width = (int)strlen(text) * 8 * scale;

    SDL_RenderSetScale(renderer, (float)scale, (float)scale);

    /* avec l'echelle, les coordonnees sont aussi multipliees : on divise */
    stringRGBA(renderer, (centerX - width / 2) / scale, y / scale, text, r, g, b, 255);

    SDL_RenderSetScale(renderer, 1.0f, 1.0f);
}

/* renvoie le numero du bouton sous le point (x, y), ou -1 si aucun */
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

/* dessine tout le menu. hovered : le bouton sous la souris (-1 si aucun) */
static void drawMenu(SDL_Renderer *renderer, int hovered)
{
    const char *labels[MENU_BUTTONS] = {"2 JOUEURS", "IA NIVEAU 1", "IA NIVEAU 2", "QUITTER"};
    int i;
    int top;

    /* fond beige, comme les cases claires du plateau */
    SDL_SetRenderDrawColor(renderer, 245, 222, 179, 255);
    SDL_RenderClear(renderer);

    /* le titre */
    drawText(renderer, "ECHECS", WINDOW_SIZE / 2, 70, 6, 139, 69, 19);
    drawText(renderer, "Choisissez un mode de jeu", WINDOW_SIZE / 2, 170, 2, 60, 30, 10);

    for (i = 0; i < MENU_BUTTONS; i++) {
        top = BUTTON_FIRST_Y + i * BUTTON_GAP;

        /* bouton marron, plus fonce si la souris est dessus */
        if (i == hovered) {
            roundedBoxRGBA(renderer, BUTTON_X, top, BUTTON_X + BUTTON_WIDTH, top + BUTTON_HEIGHT, 12, 90, 40, 10, 255);
        } else {
            roundedBoxRGBA(renderer, BUTTON_X, top, BUTTON_X + BUTTON_WIDTH, top + BUTTON_HEIGHT, 12, 139, 69, 19, 255);
        }

        /* le texte au milieu du bouton : 3 x 8 = 24 pixels de haut */
        drawText(renderer, labels[i], WINDOW_SIZE / 2, top + (BUTTON_HEIGHT - 24) / 2, 3, 255, 255, 255);
    }

    SDL_RenderPresent(renderer);
}

/* le menu : on attend un clic sur un bouton, ou la fermeture de la fenetre */
GameMode showMenu(SDL_Renderer *renderer)
{
    /* le bouton i donne le mode modes[i] */
    GameMode modes[MENU_BUTTONS] = {MODE_VS, MODE_IA1, MODE_IA2, MODE_QUIT};
    SDL_Event event;
    int hovered = -1;
    int clicked;

    while (1) {
        drawMenu(renderer, hovered);
        SDL_WaitEvent(&event);

        if (event.type == SDL_QUIT) {
            return MODE_QUIT;
        } else if (event.type == SDL_MOUSEMOTION) {
            /* la souris bouge : on retient le bouton survole */
            hovered = buttonAt(event.motion.x, event.motion.y);
        } else if (event.type == SDL_MOUSEBUTTONDOWN) {
            clicked = buttonAt(event.button.x, event.button.y);
            if (clicked != -1) {
                return modes[clicked];
            }
        }
    }
}

/* ---------- ecran de fin de partie ---------- */

/* le cadre au milieu du plateau */
#define END_X 80
#define END_Y 160
#define END_WIDTH 480
#define END_HEIGHT 320

/* les 2 boutons cote a cote, en bas du cadre : 0 = MENU, 1 = QUITTER */
#define END_BUTTON_WIDTH 180
#define END_BUTTON_HEIGHT 60
#define END_BUTTON_Y 380
#define END_BUTTON_GAP 40
#define END_BUTTON_FIRST_X ((WINDOW_SIZE - 2 * END_BUTTON_WIDTH - END_BUTTON_GAP) / 2)

/* renvoie le bouton de l'ecran de fin sous (x, y) : 0, 1, ou -1 si aucun */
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

/* dessine l'ecran de fin par-dessus le plateau deja dessine */
void drawEndScreen(SDL_Renderer *renderer, Game *game, GameResult result, int hovered)
{
    const char *labels[2] = {"MENU", "QUITTER"};
    int i;
    int left;

    /* voile noir transparent sur tout le plateau : on voit encore la position */
    boxRGBA(renderer, 0, 0, WINDOW_SIZE, WINDOW_SIZE, 0, 0, 0, 150);

    /* le cadre beige */
    roundedBoxRGBA(renderer, END_X, END_Y, END_X + END_WIDTH, END_Y + END_HEIGHT, 16, 245, 222, 179, 255);

    if (result == RESULT_CHECKMATE) {
        drawText(renderer, "ECHEC ET MAT", WINDOW_SIZE / 2, END_Y + 50, 4, 139, 69, 19);

        /* game->player est le joueur mat : c'est donc l'autre qui gagne */
        if (game->player == WHITE) {
            drawText(renderer, "Les Noirs gagnent !", WINDOW_SIZE / 2, END_Y + 130, 2, 60, 30, 10);
        } else {
            drawText(renderer, "Les Blancs gagnent !", WINDOW_SIZE / 2, END_Y + 130, 2, 60, 30, 10);
        }
    } else {
        drawText(renderer, "PAT", WINDOW_SIZE / 2, END_Y + 50, 4, 139, 69, 19);
        drawText(renderer, "Match nul", WINDOW_SIZE / 2, END_Y + 130, 2, 60, 30, 10);
    }

    for (i = 0; i < 2; i++) {
        left = END_BUTTON_FIRST_X + i * (END_BUTTON_WIDTH + END_BUTTON_GAP);

        /* bouton marron, plus fonce si la souris est dessus */
        if (i == hovered) {
            roundedBoxRGBA(renderer, left, END_BUTTON_Y, left + END_BUTTON_WIDTH, END_BUTTON_Y + END_BUTTON_HEIGHT, 12, 90, 40, 10, 255);
        } else {
            roundedBoxRGBA(renderer, left, END_BUTTON_Y, left + END_BUTTON_WIDTH, END_BUTTON_Y + END_BUTTON_HEIGHT, 12, 139, 69, 19, 255);
        }

        drawText(renderer, labels[i], left + END_BUTTON_WIDTH / 2, END_BUTTON_Y + (END_BUTTON_HEIGHT - 24) / 2, 3, 255, 255, 255);
    }
}