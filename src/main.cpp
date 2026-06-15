#include "Board.h"

std::array<std::array<Pieces, 8>, 8> new_board{{
    {EMPTY, EMPTY, EMPTY, EMPTY, BKING, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, BPAWN, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, WPAWN, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, WKING, EMPTY, EMPTY, EMPTY}
}};

int main(){
    Board board(new_board, WHITE, 0, BoardUtils::toSquare(2, 3), MoveState(), BoardUtils::toSquare(0, 4), BoardUtils::toSquare(7, 4));
    std::vector<Move> moves = board.generateValidMoves();
    for(Move move:moves){
        Board new_b = board.movePiece(move);
        for(int i = 0;i<8;i++){
            for(int j = 0;j<8;j++){
                std::cout << new_b.board[i][j] << " ";
            }
            std::cout << "\n";
        }
    }
}