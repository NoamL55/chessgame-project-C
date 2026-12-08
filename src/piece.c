#include "chesslib.h"

void pieceCode(Piece piece, char code[3])
{
    if (piece.type == EMPTY) {
        code[0] = ' ';
        code[1] = ' ';
        code[2] = '\0';
        return;
    }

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

    if (piece.color == WHITE) {
        code[1] = 'B';
    } else {
        code[1] = 'N';
    }

    code[2] = '\0';
}
