#include "Board.h"

//Helper functions

std::vector<Square> Board::Cross(const Square& pos,const Color& side){
    std::vector<Square> attackers;
    int file = pos%8, rank = pos/8, URlimit = (rank > file)?(8-rank):(8-file), LLlimit = (rank > file)?file:rank, ULlimit = (rank + file < 8)?file: (8 - rank), LRlimit = (rank+file < 8)?rank:(8-file);
    for(int i = 1;i<URlimit;i++){
        if(!isValid(rank+i, file+i)) continue;
        if(board[rank+i][file+i] != EMPTY && board[rank+i][file+i] != OCCUPIED){
            int row = rank + i, col = file + i;
            Square index = (Square)(row*8 + col);
            if(board[row][col] == WBISHOP && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BBISHOP && side == WHITE) attackers.push_back(index);
            if(board[row][col] == WQUEEN && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BQUEEN && side == WHITE) attackers.push_back(index);
            break;
        }
    }
    for(int i = 1;i<=LLlimit;i++){
        if(!isValid(rank-i, file-i)) continue;
        if(board[rank-i][file-i] != EMPTY && board[rank-i][file-i] != OCCUPIED){
            int row = rank - i, col = file - i;
            Square index = (Square)(row*8 + col);
            if(board[row][col] == WBISHOP && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BBISHOP && side == WHITE) attackers.push_back(index);
            if(board[row][col] == WQUEEN && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BQUEEN && side == WHITE) attackers.push_back(index);
            break;
        }
    }
    for(int i = 1;i<=ULlimit;i++){
        if(!isValid(rank+i, file-i)) continue;
        if(board[rank+i][file-i] != EMPTY && board[rank+i][file-i] != OCCUPIED){
            int row = rank + i, col = file - i;
            Square index = (Square)(row*8 + col);
            if(board[row][col] == WBISHOP && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BBISHOP && side == WHITE) attackers.push_back(index);
            if(board[row][col] == WQUEEN && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BQUEEN && side == WHITE) attackers.push_back(index);
            break;
        }
    }
    for(int i = 1;i <= LRlimit;i++){
        if(!isValid(rank-i, file+i)) continue;
        if(board[rank-i][file+i] != EMPTY && board[rank-i][file+i] != OCCUPIED){
            int row = rank - i, col = file + i;
            Square index = (Square)(row*8 + col);
            if(board[row][col] == WBISHOP && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BBISHOP && side == WHITE) attackers.push_back(index);
            if(board[row][col] == WQUEEN && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BQUEEN && side == WHITE) attackers.push_back(index);
            break;
        }
    }
    if(side == BLACK){
        if(isValid(rank+1, file - 1) && board[rank+1][file - 1] == WPAWN) attackers.push_back((Square)((rank+1)*8 + (file-1)));
        if(isValid(rank+1, file + 1) && board[rank+1][file + 1] == WPAWN) attackers.push_back((Square)((rank+1)*8 + (file+1)));
    }
    else{
        if(isValid(rank-1, file-1) && board[rank-1][file-1] == BPAWN) attackers.push_back((Square)((rank-1)*8 + (file-1)));
        if(isValid(rank-1, file+1) && board[rank-1][file+1] == BPAWN) attackers.push_back((Square)((rank-1)*8 + (file+1)));
    }
    if(side == BLACK){
        if(isValid(rank+1, file - 1) && board[rank+1][file - 1] == WKING) attackers.push_back((Square)((rank+1)*8 + (file-1)));
        if(isValid(rank+1, file + 1) && board[rank+1][file + 1] == WKING) attackers.push_back((Square)((rank+1)*8 + (file+1)));
        if(isValid(rank-1, file-1) && board[rank-1][file-1] == WKING) attackers.push_back((Square)((rank-1)*8 + (file-1)));
        if(isValid(rank-1, file+1) && board[rank-1][file+1] == WKING) attackers.push_back((Square)((rank-1)*8 + (file+1)));
    }
    else{
        if(isValid(rank+1, file - 1) && board[rank+1][file - 1] == BKING) attackers.push_back((Square)((rank+1)*8 + (file-1)));
        if(isValid(rank+1, file + 1) && board[rank+1][file + 1] == BKING) attackers.push_back((Square)((rank+1)*8 + (file+1)));
        if(isValid(rank-1, file-1) && board[rank-1][file-1] == BKING) attackers.push_back((Square)((rank-1)*8 + (file-1)));
        if(isValid(rank-1, file+1) && board[rank-1][file+1] == BKING) attackers.push_back((Square)((rank-1)*8 + (file+1)));
    }
    return attackers;
}

std::vector<Square> Board::Plus(const Square& pos,const Color& side){
    std::vector<Square> attackers;
    int file = pos%8, rank = pos/8, count = 0;
    for(int i = 1;i<(8-rank);i++){
        if(!isValid(rank + i, file)) continue;
        if(BoardUtils::isChessPiece(board[rank+i][file])){
            int row = rank + i, col = file;
            Square index = (Square)(row*8 + col);
            if(board[row][col] == WROOK && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BROOK && side == WHITE) attackers.push_back(index);
            if(board[row][col] == WQUEEN && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BQUEEN && side == WHITE) attackers.push_back(index);
            break;
        }
    }
    for(int i = -1;i>=(-rank);i--){
        if(!isValid(rank + i, file)) continue;
        if(board[rank + i][file] != EMPTY && board[rank + i][file] != OCCUPIED){
            int row = rank + i, col = file;
            Square index = (Square)(row*8 + col);
            if(board[row][col] == WROOK && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BROOK && side == WHITE) attackers.push_back(index);
            if(board[row][col] == WQUEEN && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BQUEEN && side == WHITE) attackers.push_back(index);
            break;
        }
    }
    for(int i = 1;i<(8-file);i++){
        if(!isValid(rank, file + i)) continue;
        if(board[rank][file + i] != EMPTY && board[rank][file + i] != OCCUPIED){
            int row = rank, col = file + i;
            Square index = (Square)(row*8 + col);
            if(board[row][col] == WROOK && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BROOK && side == WHITE) attackers.push_back(index);
            if(board[row][col] == WQUEEN && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BQUEEN && side == WHITE) attackers.push_back(index);
            break;
        }
    }
    for(int i = -1;i>=(-file);i--){
        if(!isValid(rank, file + i)) continue;
        if(board[rank][file + i] != EMPTY && board[rank][file + i] != OCCUPIED){
            int row = rank, col = file + i;
            Square index = (Square)(row*8 + col);
            if(board[row][col] == WROOK && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BROOK && side == WHITE) attackers.push_back(index);
            if(board[row][col] == WQUEEN && side == BLACK) attackers.push_back(index);
            if(board[row][col] == BQUEEN && side == WHITE) attackers.push_back(index);
            break;
        }
    }
    if(side == BLACK){
        if(isValid(rank, file+1) && board[rank][file+1] == WKING) attackers.push_back((Square)((rank)*8 + (file+1)));
        if(isValid(rank, file-1) && board[rank][file-1] == WKING) attackers.push_back((Square)((rank)*8 + (file-1)));
        if(isValid(rank+1, file) && board[rank+1][file] == WKING) attackers.push_back((Square)((rank+1)*8 + (file)));
        if(isValid(rank-1, file) && board[rank-1][file] == WKING) attackers.push_back((Square)((rank-1)*8 + (file)));
    }
    else{
        if(isValid(rank, file+1) && board[rank][file+1] == BKING) attackers.push_back((Square)((rank)*8 + (file+1)));
        if(isValid(rank, file-1) && board[rank][file-1] == BKING) attackers.push_back((Square)((rank)*8 + (file-1)));
        if(isValid(rank+1, file) && board[rank+1][file] == BKING) attackers.push_back((Square)((rank+1)*8 + (file)));
        if(isValid(rank-1, file) && board[rank-1][file] == BKING) attackers.push_back((Square)((rank-1)*8 + (file)));
    }
    return attackers;
}

std::vector<Square> Board::L(const Square& pos,const Color& side){
    std::vector<Square> attackers;
    int file = pos%8, rank = pos/8, count = 0;
    int dr[8] = {1, 1, -1, -1, 2, 2, -2,-2};
    int df[8] = {2, -2, 2, -2, 1, -1, 1, -1};
    for(int i = 0;i<8;i++){
        int new_rank = rank+dr[i];
        int new_file = file+df[i];
        if(!isValid(new_rank, new_file)) continue;
        if(BoardUtils::isChessPiece(board[new_rank][new_file]) && !BoardUtils::isSameColor(board[new_rank][new_file], board[rank][file])){
            if(BoardUtils::what_piece(board[new_rank][new_file]) == KNIGHT){
                attackers.push_back(BoardUtils::toSquare(new_rank, new_file));
            }
        }
    }
    return attackers;
}

std::vector<Move> Board::castlingMoves(const Square& pos, const Color& side){
    std::vector<Move> moves;
    if(side == WHITE){
        if(castlingRights & WHITE_KINGSIDE){
            if(!BoardUtils::isChessPiece(board[7][5]) && !BoardUtils::isChessPiece(board[7][6])){
                moves.push_back(Move(pos, BoardUtils::toSquare(7, 6), NILL, false, true));
            }
        }
        if(castlingRights & WHITE_QUEENSIDE){
            if(!BoardUtils::isChessPiece(board[7][3]) && !BoardUtils::isChessPiece(board[7][2]) && !BoardUtils::isChessPiece(board[7][1])){
                moves.push_back(Move(pos, BoardUtils::toSquare(7, 2), NILL, false, true));
            }
        }
    }
    else{
        if(castlingRights & BLACK_KINGSIDE){
            if(!BoardUtils::isChessPiece(board[0][5]) && !BoardUtils::isChessPiece(board[0][6])){
                moves.push_back(Move(pos, BoardUtils::toSquare(0, 6), NILL, false, true));
            }
        }
        if(castlingRights & BLACK_QUEENSIDE){
            if(!BoardUtils::isChessPiece(board[0][3]) && !BoardUtils::isChessPiece(board[0][2]) && !BoardUtils::isChessPiece(board[0][1])){
                moves.push_back(Move(pos, BoardUtils::toSquare(0, 2), NILL, false, true));
            }
        }
    }
    return moves;
}


PieceType BoardUtils::what_piece(const Pieces& piece){
    if(piece == WPAWN || piece == BPAWN) return PAWN;
    else if(piece == WROOK || piece == BROOK) return ROOK;
    else if(piece == WKNIGHT || piece == BKNIGHT) return KNIGHT;
    else if(piece == WBISHOP || piece == BBISHOP) return BISHOP;
    else if(piece == WQUEEN || piece == BQUEEN) return QUEEN;
    else if(piece == WKING || piece == BKING) return KING;
    else return NILL;
}

bool BoardUtils::isChessPiece(const Pieces& piece){
    if(piece == EMPTY || piece == OCCUPIED || piece == OCCUPIEDPIECE) return false;
    return true;
}

bool BoardUtils::isSameColor(const Pieces& piece1, const Pieces& piece2){
    if(!isChessPiece(piece1) || !isChessPiece(piece2)) return false;
    if(piece1%2 == piece2%2) return true;
    return false;
}

bool Board::isLegalMoveRook(const Move& move){
    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;
    if(rank1 != rank2 && file1 != file2) return false;
    int dr = rank2 - rank1, df = file2 - file1;
    if(dr != 0) dr = (dr > 0)?1:-1;
    if(df != 0) df = (df > 0)?1:-1;
    for(int i = 1;isValidIndex(rank1 + dr*i, file1 + df*i) == true;i++){
        if(rank1 + dr*i == rank2 && file1 + df*i == file2) break;
        if(BoardUtils::isChessPiece(board[rank1 + dr*i][file1 + df*i])) return false;
    }
    if(BoardUtils::isChessPiece(board[rank2][file2]) && BoardUtils::isSameColor(board[rank1][file1], board[rank2][file2]))
        return false;
    return true;
}

bool Board::isLegalMoveBishop(const Move& move){
    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;
    if((rank2 - rank1 != file2 - file1) && (rank2 - rank1 != file1 - file2)) return false;
    int dr = rank2 - rank1, df = (file2 - file1);
    dr = (dr > 0)?1:-1;
    df = (df > 0)?1:-1;
    int file = file1, rank=rank1;
    while(isValidIndex(rank, file) == true){
        rank += dr;
        file += df;
        if(rank == rank2 && file == file2) break;
        if(BoardUtils::isChessPiece(board[rank][file])) return false;
    }
    return true;
}

bool Board::isLegalMoveKnight(const Move& move){
    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;
    int index1 = BoardUtils::mod(rank2 - rank1), index2 = BoardUtils::mod(file2 - file1);
    if(index1 != 2*index2 && index2 != 2*index1) return false;
    if(index1 == 0 || index2 == 0) return false;
    if(BoardUtils::isChessPiece(board[rank2][file2]) && BoardUtils::isSameColor(board[rank1][file1], board[rank2][file2]))
        return false;
    return true;
}

bool Board::isLegalMoveQueen(const Move& move){
    bool check1 = isLegalMoveBishop(move), check2 = isLegalMoveRook(move);
    if(check1 || check2) return true;
    return false;
}

bool Board::isLegalMoveKing(const Move& move){
    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;
    int diff1 = BoardUtils::mod(file2 - file1), diff2 = BoardUtils::mod(rank2 - rank1);
    if((diff1 > 1 || diff2 > 1) && !move.isCastle) return false;
    if(move.isCastle){
        if((rank1 != 0 || rank2 != 0) && (rank1 != 7 || rank2 != 7)) return false;
        if(diff1 != 2) return false;
        if(sideToMove == WHITE){
            if(file1 != 4) return false;
            if(file2 != 6 && file2 != 2) return false;
        }
        else{
            if(file1 != 4) return false;
            if(file2 != 6 && file2 != 2) return false;
        }
    }
    return true;
}

bool Board::isLegalMovePawn(const Move& move, const Color& side){
    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8, diff1 = file2-file1, diff2 = rank2 - rank1;
    if(diff2 > 0 && side == WHITE) return false;
    if(diff2 < 0 && side == BLACK) return false;
    if(diff2 == -2 || diff2 == 2){
        if(side == WHITE){
            if(rank1 != 6) return false;
            if(diff1 != 0) return false;
            if(BoardUtils::isChessPiece(board[rank1-1][file1]) || BoardUtils::isChessPiece(board[rank2][file2])) return false;
        }
        else{
            if(rank1 != 1) return false;
            if(diff1 != 0) return false;
            if(BoardUtils::isChessPiece(board[rank1+1][file1]) || BoardUtils::isChessPiece(board[rank2][file2])) return false;
        }
    }
    if(side == WHITE){
        if(diff2 != -2 && diff2 != -1) return false;
        if(diff2 != -2 && diff1 != -1 && diff1 != 1 && diff1 != 0) return false;
        if(diff2 == -2 && diff1 != 0) return false;
        if(diff2 == -2 && rank1 != 6) return false;
        return true;
    }
    else{
        if(diff2 != 2 && diff2 != 1) return false;
        if(diff2 != 2 && diff1 != -1 && diff1 != 1 && diff1 != 0) return false;
        if(diff2 == 2 && diff1 != 0) return false;
        if(diff2 == 2 && rank1 != 1) return false;
        return true;
    }
    return false;
}

Square BoardUtils::toSquare(int rank, int file){
    Square pos = Square((rank)*8 + file);
    return pos;
}

std::vector<Move> BoardUtils::promotionGenerations(const Square& from, const Square& to){
    std::vector<Move> moves;
    moves.push_back(Move(from, to, ROOK, false, false));
    moves.push_back(Move(from, to, KNIGHT, false, false));
    moves.push_back(Move(from, to, BISHOP, false, false));
    moves.push_back(Move(from, to, QUEEN, false, false));
    return moves;
}

Color BoardUtils::whatColor(const Pieces& piece){
    if(BoardUtils::isChessPiece(piece)){
        if(piece%2 == 0){
            return WHITE;
        }
        else{
            return BLACK;
        }
    }
    return WHITE;
}

Color BoardUtils::oppositeColor(const Pieces& piece){
    if(whatColor(piece) == WHITE){
        return BLACK;
    }
    else{
        return WHITE;
    }
}

//Constructors Definition

Board::Board(){
    this->board = Default_Board;
    this->sideToMove = WHITE;
    this->castlingRights = Default_Rights;
    this->enPassantSquare = NO_SQUARE;
    this->BlackKing = E1;
    this->WhiteKing = E8;
}

Board::Board(std::array<std::array<Pieces, 8>, 8> board, Color sideToMove, CastlingRights castlingRights, Square enPassantSquare, Square BlackKing, Square WhiteKing){
    this->board = board;
    this->sideToMove = sideToMove;
    this->castlingRights = castlingRights;
    this->enPassantSquare = enPassantSquare;
    this->BlackKing = BlackKing;
    this->WhiteKing = WhiteKing;
}

//Methods Definition

bool Board::isValidIndex(int row, int col){
    if(row >= 8 || row < 0) return false;
    if(col >= 8 || col < 0) return false;
    if(this->board[row][col] != EMPTY && this->board[row][col] != OCCUPIED) return false;
    return true;
}

bool Board::isValid(int row, int col){
    if(row >= 8 || row < 0) return false;
    if(col >= 8 || col < 0) return false;
    return true;
}

//Occupied function supporters

int Board::Occupied_King(std::array<std::array<Pieces, 8>, 8>& board_occupied, const Square& pos){
    int position = pos, file = pos%8, rank = pos/8, count = 0;
    for(int i = -1; i <= 1; i++){
        for(int j = -1; j <= 1; j++){
            if(i == 0 && j == 0) continue;
            if(!isValid(rank + i, file + j)) continue;
            if(isValidIndex(rank + i, file + j)){
                board_occupied[rank+i][file+j] = OCCUPIED;
                count++;
            }
            if(board[rank + i][file+j] != EMPTY && board[rank + i][file+j] != OCCUPIED){
                board_occupied[rank+i][file+j] = OCCUPIEDPIECE;
            }
        }
    }
    if(!count) return 0;
    return 1;
}

int Board::Occupied_Rook(std::array<std::array<Pieces, 8>, 8>& board_occupied, const Square& pos){
    int file = pos%8, rank = pos/8, count = 0;
    for(int i = 0;i<(8-rank);i++){
        if(!isValid(rank + i, file)) continue;
        if(isValidIndex(rank + i, file)){
            count++;
            board_occupied[rank + i][file] = OCCUPIED;
        }
        if(board[rank + i][file] != EMPTY && board[rank + i][file] != OCCUPIED){
            board_occupied[rank+i][file] = OCCUPIEDPIECE;
            break;
        }
    }
    for(int i = -1;i>=(-rank);i--){
        if(!isValid(rank + i, file)) continue;
        if(isValidIndex(rank + i, file)){
            count++;
            board_occupied[rank + i][file] = OCCUPIED;
        }
        if(board[rank + i][file] != EMPTY && board[rank + i][file] != OCCUPIED){
            board_occupied[rank+i][file] = OCCUPIEDPIECE;
            break;
        }
    }
    for(int i = 0;i<(8-file);i++){
        if(!isValid(rank, file + i)) continue;
        if(isValidIndex(rank, file + i)){
            count++;
            board_occupied[rank][file + i] = OCCUPIED;
        }
        if(board[rank][file + i] != EMPTY && board[rank][file + i] != OCCUPIED){
            board_occupied[rank][file + i] = OCCUPIEDPIECE;
            break;
        }
    }
    for(int i = -1;i>=(-file);i--){
        if(!isValid(rank, file + i)) continue;
        if(isValidIndex(rank, file + i)){
            count++;
            board_occupied[rank][file+i] = OCCUPIED;
        }
        if(board[rank][file + i] != EMPTY && board[rank][file + i] != OCCUPIED){
            board_occupied[rank][file+i] = OCCUPIEDPIECE;
            break;
        }
    }
    if(!count) return 0;
    return 1;
}

int Board::Occupied_Bishop(std::array<std::array<Pieces, 8>, 8>& board_occupied, const Square& pos){
    int file = pos%8, rank = pos/8, count = 0, URlimit = (rank > file)?(8-rank):(8-file), LLlimit = (rank > file)?file:rank, ULlimit = (rank + file < 8)?file: (8 - rank), LRlimit = (rank+file < 8)?rank:(8-file);
    for(int i = 1;i<URlimit;i++){
        if(!isValid(rank+i, file+i)) continue;
        if(isValidIndex(rank+i, file+i)){
            count++;
            board_occupied[rank+i][file+i] = OCCUPIED;
        }
        if(board[rank+i][file+i] != EMPTY && board[rank+i][file+i] != OCCUPIED){
            board_occupied[rank+i][file+i] = OCCUPIEDPIECE;
            break;
        }
    }
    for(int i = 1;i<=LLlimit;i++){
        if(!isValid(rank-i, file-i)) continue;
        if(isValidIndex(rank-i, file-i)){
            count++;
            board_occupied[rank-i][file-i] = OCCUPIED;
        }
        if(board[rank-i][file-i] != EMPTY && board[rank-i][file-i] != OCCUPIED){
            board_occupied[rank-i][file-i] = OCCUPIEDPIECE;
            break;
        }
    }
    for(int i = 1;i<=ULlimit;i++){
        if(!isValid(rank+i, file-i)) continue;
        if(isValidIndex(rank+i, file-i)){
            count++;
            board_occupied[rank+i][file-i] = OCCUPIED;
        }
        if(board[rank+i][file-i] != EMPTY && board[rank+i][file-i] != OCCUPIED){
            board_occupied[rank+i][file-i] = OCCUPIEDPIECE;
            break;
        }
    }
    for(int i = 1;i <= LRlimit;i++){
        if(!isValid(rank-i, file+i)) continue;
        if(isValidIndex(rank-i, file+i)){
            count++;
            board_occupied[rank-i][file+i] = OCCUPIED;
        }
        if(board[rank-i][file+i] != EMPTY && board[rank-i][file+i] != OCCUPIED){
            board_occupied[rank-i][file+i] = OCCUPIEDPIECE;
            break;
        }
    }
    if(!count) return 0;
    return 1;
}

int Board::Occupied_Queen(std::array<std::array<Pieces, 8>, 8>& board_occupied, const Square& pos){
    int k1 = Occupied_Bishop(board_occupied, pos), k2 = Occupied_Rook(board_occupied, pos);
    if(k1 || k2) return 1;
    return 0;
}

int Board::Occupied_Knight(std::array<std::array<Pieces, 8>, 8>& board_occupied, const Square& pos){
    int file = pos%8, rank = pos/8, count = 0;
    for(int i = -1;i<1;i++){
        if(i == 0) continue;
        if(isValidIndex(rank + 2*i, file + i)){
            count++;
            board_occupied[rank + 2*i][file + i] = OCCUPIED;
        }

        if(isValidIndex(rank + i, file + 2*i)){
            count++;
            board_occupied[rank + i][file + 2*i] = OCCUPIED;
        }
        if(isValid(rank + i, file + 2*i) && board[rank + i][file + 2*i] != EMPTY && board[rank + i][file + 2*i] != OCCUPIED){
            board_occupied[rank+i][file+2*i] = OCCUPIEDPIECE;
        }
        if(isValid(rank + 2*i, file + i) && board[rank + 2*i][file + i] != EMPTY && board[rank + 2*i][file + i] != OCCUPIED){
            board_occupied[rank+2*i][file+i] = OCCUPIEDPIECE;
        }
    }
    for(int i = -1;i<1;i++){
        if(i == 0) continue;
        if(isValidIndex(rank + 2*i, file - i)){
            count++;
            board_occupied[rank + 2*i][file - i] = OCCUPIED;
        }
        if(isValidIndex(rank + i, file - 2*i)){
            count++;
            board_occupied[rank + i][file - 2*i] = OCCUPIED;
        }
        if(isValid(rank + 2*i, file - i) && board[rank + 2*i][file - i] != EMPTY && board[rank + 2*i][file - i] != OCCUPIED){
            board_occupied[rank + 2*i][file - i] = OCCUPIEDPIECE;
        }
        if(isValid(rank + i, file - 2*i) && board[rank + i][file - 2*i] != EMPTY && board[rank + i][file - 2*i] != OCCUPIED){
            board_occupied[rank+i][file - 2*i] = OCCUPIEDPIECE;
        }
    }
    if(!count){
        return 0;
    }
    return 1;
}

int Board::Occupied_Pawn(std::array<std::array<Pieces, 8>, 8>& board_occupied, const Square& pos, int side){
    int file = pos%8, rank = pos/8, count = 0;
    if(!side){
        side = -1;
    }
    for(int i = -1;i<1;i++){
        if(i==0) continue;
        if(!isValid(rank + side, file + i)) continue;
        if(isValidIndex(rank + side, file + i)){
            count++;
            board_occupied[rank + side][file + i] = OCCUPIED;
        }
        if(board[rank + side][file+i] != EMPTY && board[rank + side][file + i] != OCCUPIED){
            board_occupied[rank + side][file + i] = OCCUPIEDPIECE;
        }
    }
    if(!count) return 0;
    return 1;
}

//occupied funtion

std::array<std::array<Pieces, 8>, 8> Board::Occupied(int side){
    std::array<std::array<Pieces, 8>, 8> board_occupied;
    board_occupied = board;
    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            if(board[i][j]%2 == 1 && side == 0){
                Square pos = (Square)(i*8+j);
                switch(board[i][j]){
                    case WPAWN:
                        Occupied_Pawn(board_occupied, pos, side);
                        break;
                    case WROOK:
                        Occupied_Rook(board_occupied, pos);
                        break;
                    case WKNIGHT:
                        Occupied_Knight(board_occupied, pos);
                        break;
                    case WBISHOP:
                        Occupied_Bishop(board_occupied, pos);
                        break;
                    case WQUEEN:
                        Occupied_Queen(board_occupied, pos);
                        break;
                    case WKING:
                        Occupied_King(board_occupied, pos);
                        break;
                }
            }
            if(board[i][j]%2 == 0 && side == 1){
                Square pos = (Square)(i*8+j);
                switch(board[i][j]){
                    case BPAWN:
                        Occupied_Pawn(board_occupied, pos, side);
                        break;
                    case BROOK:
                        Occupied_Rook(board_occupied, pos);
                        break;
                    case BKNIGHT:
                        Occupied_Knight(board_occupied, pos);
                        break;
                    case BBISHOP:
                        Occupied_Bishop(board_occupied, pos);
                        break;
                    case BQUEEN:
                        Occupied_Queen(board_occupied, pos);
                        break;
                    case BKING:
                        Occupied_King(board_occupied, pos);
                        break;
                }
            }
        }
    }
    return board_occupied;
}

//Attackers function

std::vector<Square> Board::Attackers(const Square& pos, Color side){
    std::vector<Square> attackers = Cross(pos, side);
    std::vector<Square> plus_attackers = Plus(pos, side);
    std::vector<Square> L_attackers = L(pos, side);
    attackers.insert(attackers.end(), plus_attackers.begin(), plus_attackers.end());
    attackers.insert(attackers.end(), L_attackers.begin(), L_attackers.end());
    return attackers;
}

//check funtions

bool Board::isEnpassant(const Square& pos1, const Square& pos2){
    int file1 = pos1%8, file2 = pos2%8, rank1 = pos1/8, rank2 = pos2/8;
    if(enPassantSquare == NO_SQUARE) return false;
    if((!isValid(rank1, file1)) || (!isValid(rank2, file2))) return false;
    if(rank1 != rank2) return false;
    if(file1 != file2 - 1 && file2 != file1 - 1) return false;
    if(board[rank1][file1] == WPAWN && board[rank2][file2] == BPAWN){
        Square index1 = (Square)((file1) + 8*(rank1+1)), index2 = (Square)((file2) + 8*(rank2-1));
        if(enPassantSquare == index1 || enPassantSquare == index2) return true;
    }
    else if(board[rank1][file1] == BPAWN && board[rank2][file2] == WPAWN){
        Square index1 = (Square)((file1) + 8*(rank1-1)), index2 = (Square)((file2) + 8*(rank2+1));
        if(enPassantSquare == index1 || enPassantSquare == index2) return true;
    }
    return false;
}


bool Board::ischeck(const Color& side){
    std::vector<Square> attackers;
    if(side == BLACK){
        attackers = Attackers(BlackKing, BLACK);
    }
    else{
        attackers = Attackers(WhiteKing, WHITE); 
    }
    if(attackers.size() == 0){
        return false;
    }
    return true;
}

bool Board::ischeckmate(){
    std::vector<Move> moves = generateValidMoves();
    Square pos;
    if(sideToMove == WHITE){
        pos = WhiteKing;
    }
    else{
        pos = BlackKing;
    }
    std::vector<Square> attackers = Attackers(pos, sideToMove);
    if(moves.empty()){
        if(!attackers.empty()){
            return true;
        }
        else{
            return false;
        }
    }
    return false;
}

bool Board::isstalemate(){
    std::vector<Move> moves = generateValidMoves();
    Square pos;
    if(sideToMove == WHITE){
        pos = WhiteKing;
    }
    else{
        pos = BlackKing;
    }
    std::vector<Square> attackers = Attackers(pos, sideToMove);
    if(moves.empty()){
        if(!attackers.empty()){
            return false;
        }
        else{
            return true;
        }
    }
    return false;
}

//Legal Move

Board Board::movePiece(const Move& move){
    Board new_board = *this;
    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;
    new_board.enPassantSquare = NO_SQUARE;
    if(move.isCastle){
        if (board[rank1][file1] == WKING) {
            new_board.board[rank1][file1] = EMPTY;   // clear E1
            new_board.board[rank2][file2] = WKING;   // place king (G1 or C1)
            if (file2 == 6) {                         // kingside
                new_board.board[7][7] = EMPTY;        // clear H1
                new_board.board[7][5] = WROOK;        // place on F1
            } else {                                  // queenside
                new_board.board[7][0] = EMPTY;        // clear A1
                new_board.board[7][3] = WROOK;        // place on D1
            }
            new_board.castlingRights &= ~(WHITE_KINGSIDE | WHITE_QUEENSIDE);
            new_board.sideToMove = BLACK;
            new_board.WhiteKing = BoardUtils::toSquare(rank2, file2);
        } else {
            new_board.board[rank1][file1] = EMPTY;   // clear E8
            new_board.board[rank2][file2] = BKING;
            if (file2 == 6) {                         // kingside
                new_board.board[0][7] = EMPTY;        // clear H8
                new_board.board[0][5] = BROOK;        // place on F8
            } else {                                  // queenside
                new_board.board[0][0] = EMPTY;        // clear A8
                new_board.board[0][3] = BROOK;        // place on D8
            }
            new_board.castlingRights &= ~(BLACK_KINGSIDE | BLACK_QUEENSIDE);
            new_board.sideToMove = WHITE;
            new_board.BlackKing = BoardUtils::toSquare(rank2, file2);
        }
        return new_board;
    }
    if(move.isEnPassant){
        new_board.board[rank1][file1] = EMPTY;
        new_board.board[rank2][file2] = board[rank1][file1];
        new_board.board[rank1][file2] = EMPTY;
        new_board.sideToMove = BoardUtils::oppositeColor(board[rank1][file1]);
        return new_board; 
    }
    if(move.promotion != NILL){
        switch (move.promotion)
        {
        case ROOK:
            new_board.board[rank1][file1] = EMPTY;
            if(board[rank1][file1]%2 == WHITE){
                new_board.board[rank2][file2] = WROOK;
            }
            else{
                new_board.board[rank2][file2] = BROOK;
            }
            break;
        
        case KNIGHT:
            new_board.board[rank1][file1] = EMPTY;
            if(board[rank1][file1]%2 == WHITE){
                new_board.board[rank2][file2] = WKNIGHT;
            }
            else{
                new_board.board[rank2][file2] = BKNIGHT;
            }
            break;
        case BISHOP:
            new_board.board[rank1][file1] = EMPTY;
            if(board[rank1][file1]%2 == WHITE){
                new_board.board[rank2][file2] = WBISHOP;
            }
            else{
                new_board.board[rank2][file2] = BBISHOP;
            }
            break;
        case QUEEN:
            new_board.board[rank1][file1] = EMPTY;
            if(board[rank1][file1]%2 == WHITE){
                new_board.board[rank2][file2] = WQUEEN;
            }
            else{
                new_board.board[rank2][file2] = BQUEEN;
            }
            break;
        }
        new_board.sideToMove = BoardUtils::oppositeColor(board[rank1][file1]);
        return new_board;
    }
    new_board.board[rank1][file1] = EMPTY;
    new_board.board[rank2][file2] = board[rank1][file1];
    new_board.sideToMove = BoardUtils::oppositeColor(board[rank1][file1]);
    if(board[rank1][file1] == WKING){
        new_board.WhiteKing = BoardUtils::toSquare(rank2,file2);
        new_board.castlingRights &= (~WHITE_KINGSIDE);
        new_board.castlingRights &= (~WHITE_QUEENSIDE);
    }
    if(board[rank1][file1] == BKING){
        new_board.BlackKing = BoardUtils::toSquare(rank2,file2);
        new_board.castlingRights &= (~BLACK_KINGSIDE);
        new_board.castlingRights &= (~BLACK_QUEENSIDE);
    }
    if(board[rank1][file1] == WROOK || board[rank2][file2] == WROOK){
        if(rank1 == 7 && file1 == 7){
            new_board.castlingRights &= (~WHITE_KINGSIDE);
        }
        if(rank1 == 7 && file1 == 0){
            new_board.castlingRights &= (~WHITE_QUEENSIDE);
        }
    }
    if(board[rank1][file1] == BROOK || board[rank2][file2] == BROOK){
        if(rank1 == 0 && file1 == 7){
            new_board.castlingRights &= (~BLACK_KINGSIDE);
        }
        if(rank1 == 0 && file1 == 0){
            new_board.castlingRights &= (~BLACK_QUEENSIDE);
        }
    }
    if(BoardUtils::what_piece(board[rank1][file1]) == PAWN && (rank2 - rank1 == 2 || rank1 - rank2 == 2)){
        new_board.enPassantSquare = BoardUtils::toSquare(rank1 + (rank2 - rank1)/2, file1);
    }
    return new_board;
}

bool Board::isLegalMove(const Move& move){
    if(move.isCastle && move.isEnPassant) return false;
    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;
    if(!isValid(rank1, file1)) return false;
    if(!isValid(rank2, file2)) return false;
    if(board[rank1][file1] == EMPTY) return false;
    if((board[rank1][file1]%2 != sideToMove || (board[rank2][file2] != EMPTY && board[rank2][file2]%2 == sideToMove))) return false;
    if(move.isCastle){
        if(board[rank1][file1] != WKING && board[rank1][file1] != BKING) return false; 
        if(sideToMove == WHITE && (!(castlingRights & WHITE_KINGSIDE)) && (!(castlingRights & WHITE_QUEENSIDE))) return false;
        if(sideToMove == BLACK && (!(castlingRights & BLACK_KINGSIDE)) && (!(castlingRights & BLACK_QUEENSIDE))) return false;
        if(sideToMove == WHITE){
            if(rank1 != rank2) return false;
            if(rank1 != 7) return false;
            if((castlingRights & WHITE_KINGSIDE) && file2 == 6){
                std::vector<Square> attackers_4 = Attackers(WhiteKing, WHITE), attackers_5 = Attackers(BoardUtils::toSquare(7, 5), WHITE), attackers_6 = Attackers(BoardUtils::toSquare(7, 6), WHITE);
                if(attackers_4.size() > 0 || attackers_5.size() > 0 || attackers_6.size() > 0) return false;
                if(board[7][6] != EMPTY || board[7][5] != EMPTY) return false;
            }
            if((castlingRights & WHITE_QUEENSIDE) && file2 == 2){
                std::vector<Square> attackers_1 = Attackers(WhiteKing, WHITE), attackers_2 = Attackers(BoardUtils::toSquare(7, 3), WHITE), attackers_3 = Attackers(BoardUtils::toSquare(7, 2), WHITE);
                if(attackers_1.size() > 0 || attackers_2.size() > 0 || attackers_3.size() > 0) return false;
                if(board[7][3] != EMPTY || board[7][2] != EMPTY || board[7][1] != EMPTY) return false;
            }
        }
        else{
            if(rank1 != rank2) return false;
            if(rank1 != 0) return false;
            if((castlingRights & BLACK_KINGSIDE) && file2 == 6){
                std::vector<Square> attackers_4 = Attackers(BlackKing, BLACK), attackers_5 = Attackers(BoardUtils::toSquare(0, 5), BLACK), attackers_6 = Attackers(BoardUtils::toSquare(0, 6), BLACK);
                if(attackers_4.size() > 0 || attackers_5.size() > 0 || attackers_6.size() > 0) return false;
                if(board[0][6] != EMPTY || board[0][5] != EMPTY) return false;
            }
            if((castlingRights & BLACK_QUEENSIDE) && file2 == 2){
                std::vector<Square> attackers_1 = Attackers(BlackKing, BLACK), attackers_2 = Attackers(BoardUtils::toSquare(0, 3), BLACK), attackers_3 = Attackers(BoardUtils::toSquare(0, 2), BLACK);
                if(attackers_1.size() > 0 || attackers_2.size() > 0 || attackers_3.size() > 0) return false;
                if(board[0][3] != EMPTY || board[0][2] != EMPTY || board[0][1] != EMPTY) return false;
            }
        }
    }
    else if(move.isEnPassant){
        if(enPassantSquare == NO_SQUARE) return false;
        Square next1, next2;
        if(sideToMove == WHITE){
            next1 = Square((rank1-1)*8 + file1 + 1);
            next2 = Square((rank1-1)*8 + file1 - 1);
        }
        else{
            next1 = Square((rank1 + 1) * 8 + file1 + 1);
            next2 = Square((rank1 + 1)*8 + file1 - 1);
        }
        if(enPassantSquare != next1 && enPassantSquare != next2) return false;
    }
    else if(move.promotion != NILL){
        if(sideToMove == WHITE){
            if(rank2 - rank1 != -1) return false;
            if(file2-file1 != -1 && file2-file1 != 0 && file2-file1 != 1) return false;
        }
        else{
            if(rank2 - rank1 != 1) return false;
            if(file2-file1 != -1 && file2-file1 != 0 && file2-file1 != 1) return false;
        }
        if(move.promotion == KING) return false;
        if(BoardUtils::isChessPiece(board[rank2][file2]) && BoardUtils::isSameColor(board[rank2][file2], board[rank1][file1])) return false;
    }
    Board new_board = movePiece(move);
    switch (BoardUtils::what_piece(board[rank1][file1]))
    {
    case ROOK:
        if(!Board::isLegalMoveRook(move)) return false;
        break;
    
    case BISHOP:
        if(!Board::isLegalMoveBishop(move)) return false;
        break;
    
    case KNIGHT:
        if(!Board::isLegalMoveKnight(move)) return false;
        break;

    case QUEEN:
        if(!Board::isLegalMoveQueen(move)) return false;
        break;
    
    case KING:
        if(!Board::isLegalMoveKing(move)) return false;
        break;

    case PAWN:
        if(!Board::isLegalMovePawn(move, sideToMove)) return false;
        if(file2 - file1 == -1 && !BoardUtils::isChessPiece(board[rank2][file2])) return false;
        if(file2 - file1 == 1 && !BoardUtils::isChessPiece(board[rank2][file2])) return false;
        break;
    
    default:
        break;
    }
    if(new_board.ischeck(sideToMove)) return false;
    return true;
}

//Generate Move functions

std::vector<Move> Board::generateMovesBishop(const Square& pos){
    std::vector<Move> moves;
    PieceType promotion = NILL;
    bool isEnPassant = false, isCastle = false;
    int file = pos%8, rank = pos/8;
    int dr[4] = {1, 1,-1,-1};
    int df[4] = {1,-1,1,-1};
    for(int dir=0;dir<4;dir++){
        int rank_new = rank + dr[dir];
        int file_new = file + df[dir];
        while(isValidIndex(rank_new, file_new)){
            moves.push_back(Move(pos,BoardUtils::toSquare(rank_new, file_new), promotion, isEnPassant,isCastle));
            rank_new += dr[dir];
            file_new += df[dir];
        }
        if(isValid(rank_new, file_new) && BoardUtils::isChessPiece(board[rank_new][file_new]) && !BoardUtils::isSameColor(board[rank][file], board[rank_new][file_new])){
            moves.push_back(Move(pos,BoardUtils::toSquare(rank_new,file_new), promotion,isEnPassant,isCastle));
        }
    }
    return moves;
}

std::vector<Move> Board::generateMovesRook(const Square& pos){
    std::vector<Move> moves;
    PieceType promotion = NILL;
    bool isEnPassant = false, isCastle = false;
    int file = pos%8, rank = pos/8;
    int dr[4] = {1, 0,-1,0};
    int df[4] = {0,1,0,-1};
    for(int dir=0;dir<4;dir++){
        int rank_new = rank + dr[dir];
        int file_new = file + df[dir];
        while(isValidIndex(rank_new, file_new)){
            moves.push_back(Move(pos,BoardUtils::toSquare(rank_new, file_new), promotion, isEnPassant,isCastle));
            rank_new += dr[dir];
            file_new += df[dir];
        }
        if(isValid(rank_new, file_new) && BoardUtils::isChessPiece(board[rank_new][file_new]) && !BoardUtils::isSameColor(board[rank][file], board[rank_new][file_new])){
            moves.push_back(Move(pos,BoardUtils::toSquare(rank_new,file_new), promotion,isEnPassant,isCastle));
        }
    }
    return moves;
}

std::vector<Move> Board::generateMovesQueen(const Square& pos){
    std::vector<Move> moves = generateMovesBishop(pos), rookMoves = generateMovesRook(pos);
    moves.insert(moves.end(), rookMoves.begin(), rookMoves.end());
    return moves;
}

std::vector<Move> Board::generateMovesKnight(const Square& pos){
    std::vector<Move> moves;
    PieceType promotion = NILL;
    bool isEnPassant = false, isCastle = false;
    int file = pos%8, rank = pos/8;
    int dr[8] = {1, -1, 1, -1, 2, -2, 2, -2};
    int df[8] = {2, 2, -2, -2, 1, 1, -1, -1};
    for(int dir=0;dir<8;dir++){
        int rank_new = rank + dr[dir];
        int file_new = file + df[dir];
        if(isValidIndex(rank_new, file_new)){
            moves.push_back(Move(pos, BoardUtils::toSquare(rank_new, file_new), promotion, isEnPassant, isCastle));
        }
        if(isValid(rank_new, file_new) && BoardUtils::isChessPiece(board[rank_new][file_new]) && !BoardUtils::isSameColor(board[rank][file], board[rank_new][file_new])){
            moves.push_back(Move(pos, BoardUtils::toSquare(rank_new, file_new), promotion, isEnPassant, isCastle));
        }
    }
    return moves;
}

std::vector<Move> Board::generateMovesKing(const Square& pos, const Color& side){
    std::vector<Move> castling_moves = castlingMoves(pos, side);
    std::vector<Move> moves;
    PieceType promotion = NILL;
    bool isEnPassant = false, isCastle = false;
    int file = pos%8, rank = pos/8;
    for(int i = -1;i<=1;i++){
        for(int j = -1;j<=1;j++){
            if(i == 0 && j == 0) continue;
            if(!isValid(rank+i, file+j)) continue;
            if(isValidIndex(rank+i, file+j)){
                moves.push_back(Move(pos, BoardUtils::toSquare(rank+i,file+j), promotion, isEnPassant, isCastle));
            }
            if(BoardUtils::isChessPiece(board[rank+i][file+j]) && !BoardUtils::isSameColor(board[rank][file], board[rank+i][file+j])){
                moves.push_back(Move(pos, BoardUtils::toSquare(rank+i,file+j), promotion, isEnPassant, isCastle));
            }
        }
    }
    if(!castling_moves.empty()){
        moves.insert(moves.begin(), castling_moves.begin(), castling_moves.end());
    }
    return moves;
}

std::vector<Move> Board::generateMovesPawn(const Square& pos, int side){
    std::vector<Move> moves;
    PieceType promotion = NILL;
    bool isEnPassant = false, isCastle = false;
    int file = pos%8, rank = pos/8;
    if(!side){
        side = -1;
    }
    for(int i = -1;i<=1;i++){
        if(!isValid(rank + side, file + i)) continue;
        if(isValidIndex(rank + side, file + i)){
            if(i == 0){
                Square from = pos, to = BoardUtils::toSquare(rank+side, file+i);
                if(rank + side == 0 || rank + side == 7){
                    std::vector<Move> promotion_moves = BoardUtils::promotionGenerations(from, to);
                    moves.insert(moves.end(), promotion_moves.begin(),promotion_moves.end());
                }
                else{
                    Move move(from, to, promotion, isEnPassant, isCastle);
                    moves.push_back(move);
                }
            }
            else{
                if(enPassantSquare != NO_SQUARE && enPassantSquare == BoardUtils::toSquare(rank+side,file+i)){
                    Square from = pos, to = BoardUtils::toSquare(rank+side, file+i);
                    isEnPassant = true;
                    Move move(from, to, promotion, isEnPassant, isCastle);
                    moves.push_back(move);
                    isEnPassant = false;
                }
            }
        }
        if(BoardUtils::isChessPiece(board[rank+side][file+i]) && i!=0){
            if(!BoardUtils::isSameColor(board[rank+side][file+i], board[rank][file])){
                Square from = pos, to = BoardUtils::toSquare(rank+side, file+i);
                if(rank + side == 0 || rank + side == 7){
                    std::vector<Move> promotion_moves = BoardUtils::promotionGenerations(from, to);
                    moves.insert(moves.end(), promotion_moves.begin(),promotion_moves.end());
                }
                else{
                    Move move(from, to, promotion, isEnPassant, isCastle);
                    moves.push_back(move);
                }
            }
        }
    }
    if((rank == 6 && side == -1) || (rank == 1 && side == 1)){
        if(isValidIndex(rank+2*side, file) && isValidIndex(rank+side,file)){
            moves.push_back(Move(pos, BoardUtils::toSquare(rank+2*side, file), promotion,isEnPassant,isCastle));
        }
    }
    return moves;
}

std::vector<Move> Board::generateMovesPiece(const Square& pos){
    std::vector<Move> pieceMoves;
    int file = pos%8, rank = pos/8;
    switch (BoardUtils::what_piece(board[rank][file]))
    {
    case ROOK:
        pieceMoves = generateMovesRook(pos);
        break;
    case BISHOP:
        pieceMoves = generateMovesBishop(pos);
        break;
    case KNIGHT:
        pieceMoves = generateMovesKnight(pos);
        break;
    case QUEEN:
        pieceMoves = generateMovesQueen(pos);
        break;
    case KING:
        pieceMoves = generateMovesKing(pos, sideToMove);
        break;
    case PAWN:
        pieceMoves = generateMovesPawn(pos, sideToMove);
        break;
    default:
        break;
    }
    return pieceMoves;
}

std::vector<Move> Board::generateValidMoves(){
    std::vector<Move> moves;
    int file, rank;
    if(sideToMove == WHITE){
        file = WhiteKing%8, rank = WhiteKing/8;
    }
    else{
        file = BlackKing%8, rank = BlackKing/8;
    }
    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            if(BoardUtils::isSameColor(board[i][j], board[rank][file])){
                std::vector<Move> temp_moves = generateMovesPiece(BoardUtils::toSquare(i,j));
                for(Move move:temp_moves){
                    if(isLegalMove(move)){
                        moves.push_back(move);
                    }
                }
            }
        }
    }
    return moves;
}