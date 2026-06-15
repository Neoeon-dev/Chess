#pragma once

#include "Board.h"

class Game{
public:
    Board board;
    std::vector<MoveState> prev_moves;
    
    Hashing hash;

    Game();
    Game(Board, std::vector<MoveState>, Hashing);

    int makeMove(const Move&);

    int undoMove(const MoveState&);

    std::vector<Move> generateMoves();
};