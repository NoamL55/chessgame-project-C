#include "chesslib.h"

/* code d'une piece : lettre de la piece + lettre de la couleur */
void pieceCode(Piece piece, char code[3])
{
    /* case vide : deux espaces et la fin du texte */
    if (piece.type == EMPTY) {
        code[0] = ' ';
        code[1] = ' ';
        code[2] = '\0';
        return;
    }


    /* lettre de la piece */
    switch (piece.type) {
        case PAWN:
            code[0] = 'P';
            break;
        case ROOK:
            code[0] = 'T';
            break;
        case KNIGHT:
            code[0] = 'C';
            break;
        case BISHOP:
            code[0] = 'F';
            break;
        case QUEEN:
            code[0] = 'D';
            break;
        case KING:
            code[0] = 'R';
            break;
        default:
            break;
    }


    /* lettre de la couleur */
    if (piece.color == WHITE) {
        code[1] = 'B';
    } else {
        code[1] = 'N';
    }


    /* fin du texte */
    code[2] = '\0';
}
