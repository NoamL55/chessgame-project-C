#ifndef COURSE_H
#define COURSE_H

#include "game.h"

#define COURSE_LENGTH 20

/* coup attendu de l'ouverture */
void courseMove(Game *game, Position *from, Position *to);

/* verifie que le coup est celui de l'ouverture */
int isCourseMove(Game *game, Position from, Position to);

#endif
