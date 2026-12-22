#include "Evaluation.h"

Score Evaluation::PieceScore[15] = {
    0,         // EMPTY
    0,         // OCCUPIED
    100, 100,  // Pawns
    500, 500,  // Rooks
    320, 320,  // Knights
    330, 330,  // Bishops
    900, 900,  // Queens
    0, 0,      // Kings
    0          // OCCUPIEDPIECE
};

Score Evaluation::PieceSquareTable[6][64] = {
    // PAWN
    {
         0,  0,  0,  0,  0,  0,  0,  0,
        80, 80, 85, 90, 90, 85, 80, 80,
        25, 25, 35, 45, 45, 35, 25, 25,
        10, 10, 20, 35, 35, 20, 10, 10,
         5,  5, 15, 30, 30, 15,  5,  5,
         0,  0, 10, 15, 15, 10,  0,  0,
         5, 10, 10,-15,-15, 10, 10,  5,
         0,  0,  0,  0,  0,  0,  0,  0
    },

    // ROOK
    {
         5, 10, 10, 15, 15, 10, 10,  5,
        20, 25, 25, 30, 30, 25, 25, 20,
         0,  5,  5, 10, 10,  5,  5,  0,
        -5,  0,  5, 10, 10,  5,  0, -5,
        -5,  0,  5, 10, 10,  5,  0, -5,
        -5,  0,  0,  5,  5,  0,  0, -5,
        -5,  0,  0,  5,  5,  0,  0, -5,
         0,  0,  5, 15, 15,  5,  0,  0
    },

    // KNIGHT
    {
        -50,-40,-30,-30,-30,-30,-40,-50,
        -35,-20,  0,  5,  5,  0,-20,-35,
        -25,  5, 15, 25, 25, 15,  5,-25,
        -20, 10, 25, 35, 35, 25, 10,-20,
        -20, 10, 25, 35, 35, 25, 10,-20,
        -25,  5, 20, 25, 25, 20,  5,-25,
        -35,-15,  0, 10, 10,  0,-15,-35,
        -50,-35,-25,-20,-20,-25,-35,-50
    },

    // BISHOP
    {
        -20,-10,-10,-10,-10,-10,-10,-20,
        -10, 10,  0,  0,  0,  0, 10,-10,
        -10, 10, 15, 15, 15, 15, 10,-10,
        -10,  5, 15, 25, 25, 15,  5,-10,
        -10, 10, 15, 25, 25, 15, 10,-10,
        -10, 15, 15, 20, 20, 15, 15,-10,
        -10, 20,  5,  5,  5,  5, 20,-10,
        -20,-10,-15,-10,-10,-15,-10,-20
    },

    // QUEEN
    {
        -20,-10,-10, -5, -5,-10,-10,-20,
        -10,  0,  0,  5,  5,  0,  0,-10,
        -10,  0, 10, 10, 10, 10,  0,-10,
         -5,  5, 10, 15, 15, 10,  5, -5,
         -5,  5, 10, 15, 15, 10,  5, -5,
        -10,  0,  5, 10, 10,  5,  0,-10,
        -10,  0,  5,  5,  5,  5,  0,-10,
        -20,-10,-10,  0, -5,-10,-10,-20
    },

    // KING (Opening and Middlegame)
    {
        -60,-70,-70,-80,-80,-70,-70,-60,
        -60,-70,-70,-80,-80,-70,-70,-60,
        -50,-60,-60,-70,-70,-60,-60,-50,
        -40,-50,-50,-60,-60,-50,-50,-40,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -20,-30,-30,-40,-40,-30,-30,-20,
         10, 10,-10,-20,-20,-10, 10, 10,
         20, 30, 40,  0,  0, 10, 40, 20
    }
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

    return (game.board.sideToMove == WHITE) ? score : -score;
}

Score Evaluation::evaluatePieceSquareTables(const Game& game){
    Score score = 0;

    for(int r = 0; r < 8; r++)
    {
        for(int c = 0; c < 8; c++)
        {
            Pieces p = game.board.board[r][c];

            if(!BoardUtils::isChessPiece(p))
                continue;

            int value = PieceScore[p];

            PieceType piece = BoardUtils::what_piece(p);

            if(BoardUtils::whatColor(p) == WHITE){
                score += value;
                score += PieceSquareTable[piece][8*r+c];
            }
            else{
                score -= value;
                score -= PieceSquareTable[piece][8*(7-r)+c];
            }

        }
    }

    return (game.board.sideToMove == WHITE) ? score : -score;
}