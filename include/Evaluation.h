#include "Game.h"

namespace Evaluation{
    Score evaluateNormal(const Game&);

    Score evaluatePieceSquareTables(const Game&);

    extern Score KnightScore[64];

    extern Score QueenScore[64];

    extern Score WhitePawnTable[64];

    extern Score BlackPawnTable[64];

    extern Score PieceScore[15];

    extern Score PieceSquareTable[6][64];

}