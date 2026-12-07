#include <stdio.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include "chesslib.h"

/* les boutons du menu : tous la meme taille, centres, les uns sous les autres */
#define MENU_BUTTONS 3
#define BUTTON_WIDTH 360
#define BUTTON_HEIGHT 70
#define BUTTON_X ((WINDOW_SIZE - BUTTON_WIDTH) / 2)
#define BUTTON_FIRST_Y 260
#define BUTTON_GAP 100

/* ecrit un texte centre horizontalement sur centerX.
   La police de SDL2_gfx fait 8 x 8 pixels : on agrandit tout le dessin
   avec SDL_RenderSetScale, puis on remet l'echelle normale. */
static void drawText(SDL_Renderer *renderer, const char *text, int centerX, int y,
                     int scale, Uint8 r, Uint8 g, Uint8 b)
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
    const char *labels[MENU_BUTTONS] = {"2 JOUEURS", "IA NIVEAU 1", "IA NIVEAU 2"};
    int i;
    int top;

    /* fond beige, comme les cases claires du plateau */
    SDL_SetRenderDrawColor(renderer, 245, 222, 179, 255);
    SDL_RenderClear(renderer);

    /* le titre */
    drawText(renderer, "ECHECS", WINDOW_SIZE / 2, 90, 6, 139, 69, 19);
    drawText(renderer, "Choisissez un mode de jeu", WINDOW_SIZE / 2, 190, 2, 60, 30, 10);

    for (i = 0; i < MENU_BUTTONS; i++) {
        top = BUTTON_FIRST_Y + i * BUTTON_GAP;

        /* bouton marron, plus fonce si la souris est dessus */
        if (i == hovered) {
            roundedBoxRGBA(renderer, BUTTON_X, top, BUTTON_X + BUTTON_WIDTH,
                           top + BUTTON_HEIGHT, 12, 90, 40, 10, 255);
        } else {
            roundedBoxRGBA(renderer, BUTTON_X, top, BUTTON_X + BUTTON_WIDTH,
                           top + BUTTON_HEIGHT, 12, 139, 69, 19, 255);
        }

        /* le texte au milieu du bouton : 3 x 8 = 24 pixels de haut */
        drawText(renderer, labels[i], WINDOW_SIZE / 2, top + (BUTTON_HEIGHT - 24) / 2,
                 3, 255, 255, 255);
    }

    SDL_RenderPresent(renderer);
}

/* le menu : on attend un clic sur un bouton, ou la fermeture de la fenetre */
GameMode showMenu(SDL_Renderer *renderer)
{
    /* le bouton i donne le mode modes[i] */
    GameMode modes[MENU_BUTTONS] = {MODE_VS, MODE_IA1, MODE_IA2};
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