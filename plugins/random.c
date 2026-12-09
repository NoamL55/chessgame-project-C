/* Plugin de mise en place : melange la rangee du fond au debut de la partie
 * (regles du Chess960 : fous sur des cases de couleurs differentes,
 * roi entre les deux tours). Les noirs ont la meme position, en miroir.
 * Compilation : make plugins
 * Lancement   : ./chess ./plugins/random.so
 */
#include <stdlib.h>
#include <time.h>
#include "chesslib.h"

#define MAX_TRIES 1000

/* Melange de Fisher-Yates. */
static void shuffle(Piece row[BOARD_SIZE])
{
    Piece tmp;
    int i;
    int j;

    for (i = BOARD_SIZE - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = row[i];
        row[i] = row[j];
        row[j] = tmp;
    }
}

/* Verifie les regles du Chess960 (seulement si les pieces concernees sont presentes). */
static int isValidRow(Piece row[BOARD_SIZE])
{
    int bishops[2];
    int bishopCount = 0;
    int rooks[2];
    int rookCount = 0;
    int king = -1;
    int column;

    for (column = 0; column < BOARD_SIZE; column++) {
        if (row[column].type == BISHOP && bishopCount < 2) {
            bishops[bishopCount++] = column;
        } else if (row[column].type == ROOK && rookCount < 2) {
            rooks[rookCount++] = column;
        } else if (row[column].type == KING) {
            king = column;
        }
    }

    if (bishopCount == 2 && bishops[0] % 2 == bishops[1] % 2) {
        return 0;
    }

    if (rookCount == 2 && king != -1 && (king < rooks[0] || king > rooks[1])) {
        return 0;
    }

    return 1;
}

void pluginSetup(Piece **board)
{
    static int seeded = 0;
    Piece row[BOARD_SIZE];
    int column;
    int tries = 0;

    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    /* On part de la rangee actuelle des blancs (elle peut contenir des pieces de plugins). */
    for (column = 0; column < BOARD_SIZE; column++) {
        row[column] = board[0][column];
    }

    do {
        shuffle(row);
        tries++;
    } while (!isValidRow(row) && tries < MAX_TRIES);

    for (column = 0; column < BOARD_SIZE; column++) {
        board[0][column] = row[column];
        board[0][column].color = WHITE;

        board[BOARD_SIZE - 1][column] = row[column];
        board[BOARD_SIZE - 1][column].color = BLACK;
    }
}