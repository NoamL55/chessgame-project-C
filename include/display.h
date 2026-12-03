#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL2/SDL.h>
#include "game.h"

#define SQUARE_SIZE 90
#define WINDOW_SIZE (BOARD_SIZE * SQUARE_SIZE)

/* affichage du menu */
void drawMenu(SDL_Renderer *renderer);

/* mode choisi selon le clic dans le menu */
int menuChoice(int x, int y);

/* affichage du plateau, des pieces et des petits carres */
void drawGame(SDL_Renderer *renderer, Game *game);

/* case du plateau sous la souris */
Position squareAt(int x, int y);

/* pop up */
void showPopup(SDL_Window *window, const char *text);

#endif
