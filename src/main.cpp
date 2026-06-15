#include "Board.h"
#include <unistd.h>
#include <string>

std::array<std::array<Pieces, 8>, 8> new_board{{
    {BROOK, EMPTY, EMPTY, BQUEEN, BKING, EMPTY, EMPTY, BROOK},
    {EMPTY, EMPTY, WPAWN, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, BPAWN, WPAWN, EMPTY, EMPTY, EMPTY},
    {EMPTY, WKNIGHT, EMPTY, EMPTY, WPAWN, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, BROOK, EMPTY},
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

int main(){
    Board board(Default_Board, WHITE, 15, NO_SQUARE, BoardUtils::toSquare(0, 4), BoardUtils::toSquare(7, 4));
    std::vector<Move> moves = board.generateValidMoves();
    std::cout << moves.size() << "\n";
    u_int64_t count = Perft(board, 5);
    std::cout << count << "\n";
    std::cout << Perft(board, 4) << "\n";
    std::cout << Perft(board, 3) << "\n";
    std::cout << Perft(board, 2) << "\n";
    std::cout << Perft(board, 1) << "\n";
    for(const Move& move : board.generateValidMoves())
    {
        Board next = board.movePiece(move);

        std::cout
            << move.from
            << " -> "
            << move.to
            << " : "
            << Perft(next, 3)
            << '\n';
    }
    long long sum = 0;

    for(const Move& move : moves)
    {
        long long x = Perft(board.movePiece(move), 3);
        Board next = board.movePiece(move); // B1C3
        std::cout << Perft(next, 4) << "\n";
        sum += x;
    }
    

    std::cout << sum << '\n';
}