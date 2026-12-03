#include <stdlib.h>
#include "knight.h"

/* deplacement cavalier */
int knightMove(Position from, Position to)
{
    int rowGap = abs(to.row - from.row);
    int columnGap = abs(to.column - from.column);

    return (rowGap == 2 && columnGap == 1) || (rowGap == 1 && columnGap == 2);
}
