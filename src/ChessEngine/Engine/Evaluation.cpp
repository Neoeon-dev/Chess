#include "Evaluation.h"

Score Evaluation::PieceScore[15] =
{
    0,      // EMPTY

    0,0,    // Kings

    100,100,// Pawns

    320,320,// Knights

    330,330,// Bishops

    500,500,// Rooks

    900,900,// Queens

    0,0
};

Score Evaluation::evaluateNormal(const Game& game)
{
    Score score = 0;

    for(int r = 0; r < 8; r++)
    {
        for(int c = 0; c < 8; c++)
        {
            Pieces p = game.board.board[r][c];

            if(!BoardUtils::isChessPiece(p))
                continue;

            int value = PieceScore[p];

            if(BoardUtils::whatColor(p) == WHITE)
                score += value;
            else
                score -= value;
        }
    }

    return (game.board.sideToMove == WHITE) ? -score : score;
}