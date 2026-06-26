#pragma once

#include "Board.h"
#include <cstdint>
#include <random>

class Zorbist{
public:
    static Hashing table[14][64];
    static Hashing sideKey;
    static Hashing castleKeys[16];
    static Hashing epKeys[8];

    static void init();

    static Hashing hashGen(const Board& board);

    static void hashUpdate(Hashing&, const Board&, const MoveState&);

};

class Game{
public:
    Board board;
    std::vector<MoveState> prev_moves;
    
    Hashing hash;
    int halfMoves;

    AppState appState = HOME;


    Game();
    Game(Board, std::vector<MoveState>, Hashing, int);

    void reversemove(const MoveState&);

    int makeMove(const Move&);

    int undoMove();

    std::vector<Move> generateMoves();

    void setMode(AppState state);

    void makePlayerMove(const Move&);

    void makeAIMove();
};
