#include "course.h"

/* gambit dame refuse, defense orthodoxe : 10 coups */
const char *queensGambit[COURSE_LENGTH] = {
    "D2D4", "D7D5",
    "C2C4", "E7E6",
    "B1C3", "G8F6",
    "C1G5", "F8E7",
    "E2E3", "E8G8",
    "G1F3", "B8D7",
    "A1C1", "C7C6",
    "F1D3", "D5C4",
    "D3C4", "F6D5",
    "G5E7", "D8E7"
};

/* caro-kann, variante classique : 10 coups */
const char *caroKann[COURSE_LENGTH] = {
    "E2E4", "C7C6",
    "D2D4", "D7D5",
    "B1C3", "D5E4",
    "C3E4", "C8F5",
    "E4G3", "F5G6",
    "H2H4", "H7H6",
    "G1F3", "B8D7",
    "H4H5", "G6H7",
    "F1D3", "H7D3",
    "D1D3", "E7E6"
};

/* coup attendu de l'ouverture */
void courseMove(Game *game, Position *from, Position *to)
{
    const char *move = queensGambit[game->courseStep];

    if (game->mode == MODE_CARO_KANN)
        move = caroKann[game->courseStep];

    from->column = move[0];
    from->row = move[1] - '0';
    to->column = move[2];
    to->row = move[3] - '0';
}

/* verifie que le coup est celui de l'ouverture */
int isCourseMove(Game *game, Position from, Position to)
{
    Position expectedFrom;
    Position expectedTo;

    courseMove(game, &expectedFrom, &expectedTo);

    return from.column == expectedFrom.column && from.row == expectedFrom.row
        && to.column == expectedTo.column && to.row == expectedTo.row;
}
