#include "Game.h"

Hashing BoardUtils::generateHash(Board board){
    
}

Game::Game(){
    this->board = Board();
    this->prev_moves = std::vector<MoveState>();
    this->hash = 0;
}