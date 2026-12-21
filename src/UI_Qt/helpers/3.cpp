#include <iostream>
#include <array>
using namespace std;

enum Pieces{
    EMPTY,
    OCCUPIED,
    WPAWN,
    BPAWN,
    WROOK,
    BROOK,
    WKNIGHT,
    BKNIGHT,
    WBISHOP,
    BBISHOP,
    WQUEEN,
    BQUEEN,
    WKING,
    BKING,
    OCCUPIEDPIECE
};

const std::array<std::array<Pieces, 8>, 8> Default_Board{{
    {BROOK, BKNIGHT, BBISHOP, BQUEEN, BKING, BBISHOP, BKNIGHT, BROOK},
    {BPAWN, BPAWN, BPAWN, BPAWN, BPAWN, BPAWN, BPAWN, BPAWN},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {WPAWN, WPAWN, WPAWN, WPAWN, WPAWN, WPAWN, WPAWN, WPAWN},
    {WROOK, WKNIGHT, WBISHOP, WQUEEN, WKING, WBISHOP, WKNIGHT, WROOK}
}};

int main(){
    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            cout << (Default_Board[i][j] >= 10 ? "" : "0") << Default_Board[i][j];
        }
    }
}

