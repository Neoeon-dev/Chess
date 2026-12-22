#include "MoveState.h"

//constructors definitions

MoveState::MoveState(){
    this->move = Move();
    this->CapturedPiece = Pieces::EMPTY;
    this->MovedPiece = Pieces::EMPTY;
    this->oldcastlingRights = Default_Rights;
    this->oldEnpassantSquare = Square::NO_SQUARE;
    this->oldHalfMove = 0;
    this->oldhash = 0;
    this->oldPosCastlingRook = NO_SQUARE;
    this->newPosCastlingRook = NO_SQUARE;
}

MoveState::MoveState(Move move, Pieces CapturedPiece, Pieces MovedPiece, CastlingRights oldcastlingRights, Square oldEnpassantSquare, int oldHalfMove, Hashing oldhash, Square oldPosCastlingRook, Square newPosCastlingRook){
    this->move = move;
    this->CapturedPiece = CapturedPiece;
    this->MovedPiece = MovedPiece;
    this->oldcastlingRights = oldcastlingRights;
    this->oldEnpassantSquare = oldEnpassantSquare;
    this->oldHalfMove = oldHalfMove;
    this->oldhash = oldhash;
    this->oldPosCastlingRook = oldPosCastlingRook;
    this->newPosCastlingRook = newPosCastlingRook;
}