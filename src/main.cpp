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
    std::cout << Perft(board, 1) << "\n";
    std::cout << Perft(board, 2) << "\n";
    std::cout << Perft(board, 3) << "\n";
    std::cout << Perft(board, 4) << "\n";
    std::cout << Perft(board, 5) << "\n";

    return 0;
}