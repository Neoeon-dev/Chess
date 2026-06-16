#include "Board.h"
#include <unistd.h>
#include <string>

std::array<std::array<Pieces, 8>, 8> new_board{{
    {BROOK, EMPTY, EMPTY, BQUEEN, BKING, EMPTY, EMPTY, BROOK},
    {EMPTY, EMPTY, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, BPAWN, WPAWN, EMPTY, EMPTY, EMPTY},
    {EMPTY, WKNIGHT, EMPTY, EMPTY, WPAWN, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY,EMPTY},
    {WROOK, EMPTY, EMPTY, EMPTY, WKING, EMPTY, EMPTY, WROOK}
}};

std::string names[] = {"EMPTY", "OCCUPIED", "WPAWN", "BPAWN", "WROOK", "BROOK", "WKNIGHT", "BKNIGHT", "WBISHOP", "BBISHOP", "WQUEEN", "BQUEEN", "WKING", "BKING", "OCCUPIEDPIECE"};

void print_board(const std::array<std::array<Pieces, 8>, 8>& board){
    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            std::cout << names[board[i][j]] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
    sleep(1);
}

u_int64_t Perft(Board board, int depth)
{
    if(depth == 0)
        return 1;

    u_int64_t nodes = 0;

    auto moves = board.generateValidMoves();

    for(const Move& move : moves)
    {
        nodes += Perft(board.movePiece(move), depth - 1);
    }

    return nodes;
}

void generateMovesForPiecesTill(Board board, int depth, const Square& pos)
{
    if(depth == 0)
        return;

    board.sideToMove = WHITE;

    auto moves = board.generateMovesPiece(pos);
    print_board(board.board);

    for(const Move& move : moves)
    {
        generateMovesForPiecesTill(board.movePiece(move), depth - 1, move.to);
    }
}

void generateMovesTill(Board board, int depth)
{
    if(depth == 0)
        return;

    auto moves = board.generateValidMoves();
    print_board(board.board);

    for(const Move& move : moves)
    {
        generateMovesTill(board.movePiece(move), depth - 1);
    }
}

int main(){
    Board board(Default_Board, WHITE, 15, NO_SQUARE, BoardUtils::toSquare(0, 4), BoardUtils::toSquare(7, 4));
    
    // Test all moves at depth 2 to find which has extra depth 3 moves
    auto moves1 = board.generateValidMoves();
    std::cout << "Checking depth 3 nodes for each depth 2 position:\n";
    
    for(int i = 0; i < moves1.size(); i++){
        Board board2 = board.movePiece(moves1[i]);
        auto moves2 = board2.generateValidMoves();
        
        u_int64_t totalDepth3 = 0;
        for(const Move& m2 : moves2){
            Board board3 = board2.movePiece(m2);
            auto moves3 = board3.generateValidMoves();
            totalDepth3 += moves3.size();
        }
        
        if(totalDepth3 != (u_int64_t)(20 * moves2.size())){  // After a single full move cycle
            std::cout << "After " << moves1[i].from << "->" << moves1[i].to 
                      << " then all BLACK moves: total " << totalDepth3
                      << " (expected " << (20 * moves2.size()) << " for " << moves2.size() << " BLACK moves)\n";
        }
    }

    std::cout << Perft(board, 5) << "\n";

    return 0;
}