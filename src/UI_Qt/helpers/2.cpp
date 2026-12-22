#include <iostream>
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

int main(){
    for(int i = 0;i<15;i++){
        cout << "case " << "\"" << ((i >= 10)? "" : "0") << i  << "\""<< ": " << "return ";
        if(i == EMPTY || i == OCCUPIED || i == OCCUPIEDPIECE){
            cout << "\"\"\n";
        }
        else if(i == WPAWN){
            cout << "\"wp\"\n";
        }
        else if(i == BPAWN){
            cout << "\"bp\"\n";
        }
        else if(i == WROOK){
            cout << "\"wr\"\n";
        }
        else if(i == BROOK){
            cout << "\"br\"\n";
        }
        else if(i == WBISHOP){
            cout << "\"wb\"\n";
        }
        else if(i == BBISHOP){
            cout << "\"bb\"\n";
        }
        else if(i == WQUEEN){
            cout << "\"wq\"\n";
        }
        else if(i == BQUEEN){
            cout << "\"bq\"\n";
        }
        else if(i == WKING){
            cout << "\"wk\"\n";
        }
        else if(i == BKING){
            cout << "\"bk\"\n";
        }
        else if(i == WKNIGHT){
            cout << "\"wn\"\n";
        }
        else if(i == BKNIGHT){
            cout << "\"bn\"\n";
        }
        else{
            cout << "\"\"\n";
        }
    }
}