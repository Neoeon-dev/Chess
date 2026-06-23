#pragma once

#include "Move.h"

class MoveState{
public:
    Move move;
    Pieces CapturedPiece;
    Pieces MovedPiece;
    CastlingRights oldcastlingRights;
    Square oldEnpassantSquare;
    int oldHalfMove;
    Hashing oldhash;
    Square oldPosCastlingRook;
    Square newPosCastlingRook;

    //constructors declarations

    MoveState();

    MoveState(Move, Pieces, Pieces, CastlingRights, Square, int, Hashing, Square, Square);

};