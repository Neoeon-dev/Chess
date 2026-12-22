#include "Board.h"

//Helper functions

std::vector<Square> Board::Cross(const Square& pos,const Color& side){
    std::vector<Square> attackers;
    int file = pos%8, rank = pos/8;
    int dr[4] = {1, -1, 1, -1};
    int df[4] = {1, 1, -1, -1};
    for(int dir=0;dir<4;dir++){
        int count = 0;
        int new_rank = rank + dr[dir];
        int new_file = file + df[dir];
        while(isValidIndex(new_rank, new_file)){
            new_rank += dr[dir];
            new_file += df[dir];
            count++;
        }
        if(isValid(new_rank, new_file) && BoardUtils::isChessPiece(board[new_rank][new_file]) && BoardUtils::whatColor(board[new_rank][new_file]) != side){
            PieceType piece = BoardUtils::what_piece(board[new_rank][new_file]);
            if(piece == BISHOP || piece == QUEEN){
                attackers.push_back(BoardUtils::toSquare(new_rank, new_file));
            }
            if(count == 0){
                if(piece == KING){
                    attackers.push_back(BoardUtils::toSquare(new_rank, new_file));
                }
            }
        }
    }
    int dr1[2], df1[2];
    if(side == BLACK){
        dr1[0] = 1;
        dr1[1] = 1;
        df1[0] = 1;
        df1[1] = -1;
    }
    else{
        dr1[0] = -1;
        dr1[1] = -1;
        df1[0] = 1;
        df1[1] = -1;
    }
    for(int i = 0;i<2;i++){
        int new_rank = rank + dr1[i];
        int new_file = file + df1[i];
        if(isValid(new_rank, new_file) && BoardUtils::isChessPiece(board[new_rank][new_file]) && BoardUtils::whatColor(board[new_rank][new_file]) != side){
            if(BoardUtils::what_piece(board[new_rank][new_file]) == PAWN){
                attackers.push_back(BoardUtils::toSquare(new_rank, new_file));    
            }
        }
    }
    return attackers;
}

std::vector<Square> Board::Plus(const Square& pos,const Color& side){
    std::vector<Square> attackers;
    int file = pos%8, rank = pos/8;
    int dr[4] = {1, 0, -1, 0};
    int df[4] = {0, 1, 0, -1};
    for(int dir=0;dir<4;dir++){
        int count = 0;
        int new_rank = rank + dr[dir];
        int new_file = file + df[dir];
        while(isValidIndex(new_rank, new_file)){
            new_rank += dr[dir];
            new_file += df[dir];
            count++;
        }
        if(isValid(new_rank, new_file) && BoardUtils::isChessPiece(board[new_rank][new_file]) && BoardUtils::whatColor(board[new_rank][new_file]) != side){
            PieceType piece = BoardUtils::what_piece(board[new_rank][new_file]);
            if(piece == ROOK || piece == QUEEN){
                attackers.push_back(BoardUtils::toSquare(new_rank, new_file));
            }
            if(count == 0){
                if(piece == KING){
                    attackers.push_back(BoardUtils::toSquare(new_rank, new_file));
                }
            }
        }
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
        if(BoardUtils::isChessPiece(board[new_rank][new_file]) && BoardUtils::whatColor(board[new_rank][new_file]) != side){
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
    return true;
}

bool Board::isLegalMovePawn(const Move& move, const Color& side) {
    int file1 = move.from % 8, rank1 = move.from / 8;
    int file2 = move.to % 8,   rank2 = move.to / 8;

    int df = file2 - file1;
    int dr = rank2 - rank1;

    int dir = (side == WHITE) ? -1 : 1;
    int startRank = (side == WHITE) ? 6 : 1;

    // Wrong direction
    if ((side == WHITE && dr > 0) || (side == BLACK && dr < 0))
        return false;

    // Too far sideways
    if (std::abs(df) > 1)
        return false;

    // Forward move
    if (df == 0) {
        // One step forward must be empty
        if (dr == dir) {
            return !BoardUtils::isChessPiece(board[rank2][file2]);
        }

        // Two steps forward from starting rank, both squares empty
        if (dr == 2 * dir) {
            if (rank1 != startRank) return false;
            if (BoardUtils::isChessPiece(board[rank1 + dir][file1])) return false;
            if (BoardUtils::isChessPiece(board[rank2][file2])) return false;
            return true;
        }

        return false;
    }

    // Diagonal move: capture or en passant
    if (std::abs(df) == 1 && dr == dir) {
        if (BoardUtils::isChessPiece(board[rank2][file2])) {
            return !BoardUtils::isSameColor(board[rank1][file1], board[rank2][file2]);
        }
        return move.isEnPassant;
    }

    return false;
}

bool Board::isLegalCastle(const Move& move){

    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;
    if(!isValid(rank1, file1) || !isValid(rank2, file2)) return false;

    if(rank1 != rank2) return false;

    int homeRank = (sideToMove == WHITE)?7:0;

    if(rank1 != homeRank) return false;
    if(file1 != 4) return false;
    if(file2 != 6 && file2 != 2) return false;

    PieceType piece1 = BoardUtils::what_piece(board[rank1][file1]), piece2;
    std::vector<Square> attackers_1, attackers_2, attackers_3;
    if(file2 == 6){
        if(sideToMove == WHITE){
            if(!(castlingRights & WHITE_KINGSIDE)) return false;
            piece2 = BoardUtils::what_piece(board[homeRank][7]);
            if(!BoardUtils::isSameColor(board[homeRank][7], board[rank1][file1])) return false;
            if(BoardUtils::isChessPiece(board[homeRank][5]) || BoardUtils::isChessPiece(board[homeRank][6])) return false;
            attackers_1 = Attackers(BoardUtils::toSquare(homeRank, 4), sideToMove);
            attackers_2 = Attackers(BoardUtils::toSquare(homeRank, 5), sideToMove);
            attackers_3 = Attackers(BoardUtils::toSquare(homeRank, 6), sideToMove);
        }
        else{
            if(!(castlingRights & BLACK_KINGSIDE)) return false;
            piece2 = BoardUtils::what_piece(board[homeRank][7]);
            if(!BoardUtils::isSameColor(board[homeRank][7], board[rank1][file1])) return false;
            if(BoardUtils::isChessPiece(board[homeRank][5]) || BoardUtils::isChessPiece(board[homeRank][6])) return false;
            attackers_1 = Attackers(BoardUtils::toSquare(homeRank, 4), sideToMove);
            attackers_2 = Attackers(BoardUtils::toSquare(homeRank, 5), sideToMove);
            attackers_3 = Attackers(BoardUtils::toSquare(homeRank, 6), sideToMove);
        }
    }
    else{
        if(sideToMove == WHITE){
            if(!(castlingRights & WHITE_QUEENSIDE)) return false;
            piece2 = BoardUtils::what_piece(board[homeRank][0]);
            if(!BoardUtils::isSameColor(board[homeRank][0], board[rank1][file1])) return false;
            if(BoardUtils::isChessPiece(board[homeRank][1]) || BoardUtils::isChessPiece(board[homeRank][2]) || BoardUtils::isChessPiece(board[homeRank][3])) return false;
            attackers_1 = Attackers(BoardUtils::toSquare(homeRank, 2), sideToMove);
            attackers_2 = Attackers(BoardUtils::toSquare(homeRank, 3), sideToMove);
            attackers_3 = Attackers(BoardUtils::toSquare(homeRank, 4), sideToMove);
        }
        else{
            if(!(castlingRights & BLACK_QUEENSIDE)) return false;
            piece2 = BoardUtils::what_piece(board[homeRank][0]);
            if(!BoardUtils::isSameColor(board[homeRank][0], board[rank1][file1])) return false;
            if(BoardUtils::isChessPiece(board[homeRank][1]) || BoardUtils::isChessPiece(board[homeRank][2]) || BoardUtils::isChessPiece(board[homeRank][3])) return false;
            attackers_1 = Attackers(BoardUtils::toSquare(homeRank, 2), sideToMove);
            attackers_2 = Attackers(BoardUtils::toSquare(homeRank, 3), sideToMove);
            attackers_3 = Attackers(BoardUtils::toSquare(homeRank, 4), sideToMove);
        }
    }
    if(!attackers_1.empty() || !attackers_2.empty() || !attackers_3.empty()) return false;
    if(piece1 != KING || piece2 != ROOK) return false;
    return true;
}

bool Board::isLegalEnPassant(const Move& move){

    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;

    if(!isValid(rank1, file1) || !isValid(rank2, file2)) return false;

    if(!BoardUtils::isChessPiece(board[rank1][file1])) return false;
    if(BoardUtils::isChessPiece(board[rank2][file2])) return false;

    PieceType piece = BoardUtils::what_piece(board[rank1][file1]);

    if(piece != PAWN) return false;

    if(move.to != enPassantSquare) return false;

    int dr = (sideToMove == WHITE)? -1 : 1;
    int df = 1;

    if(BoardUtils::what_piece(board[rank1][file2]) != PAWN) return false;
    
    if(dr != rank2-rank1 || df != BoardUtils::mod(file2 - file1)) return false;

    return true;
}

bool Board::isLegalPromotion(const Move& move){

    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;

    if(!isValid(rank1, file1) || !isValid(rank2, file2)) return false;

    PieceType piece = BoardUtils::what_piece(board[rank1][file1]);

    if(piece != PAWN) return false;

    if(!BoardUtils::isChessPiece(board[rank1][file1])) return false;
    if(BoardUtils::isChessPiece(board[rank2][file2]) && BoardUtils::isSameColor(board[rank1][file1], board[rank2][file2])) return false;

    int dr = (sideToMove == WHITE)? -1 : 1;
    int df = (BoardUtils::isChessPiece(board[rank2][file2]))? 1 : 0;

    if(dr != rank2 - rank1 || df != BoardUtils::mod(file2-file1)) return false;

    if(move.promotion == KING || move.promotion == PAWN) return false;

    int promotionRank = (sideToMove == WHITE)? 0:7, beforeRank = promotionRank-dr;

    if(rank1 != beforeRank || rank2 != promotionRank) return false;
    
    return true;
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

Pieces BoardUtils::convert(const PieceType& pieceType, Color side){
    Pieces piece; 
    switch (pieceType)
    {
    case PAWN:
        if(side == WHITE){
            piece = WPAWN;
        }
        else{
            piece = BPAWN;
        }
        break;

    case ROOK:
        if(side == WHITE){
            piece = WROOK;
        }
        else{
            piece = BROOK;
        }
        break;
    
    case KNIGHT:
        if(side == WHITE){
            piece = WKNIGHT;
        }
        else{
            piece = BKNIGHT;
        }
        break;
    
    case BISHOP:
        if(side == WHITE){
            piece = WBISHOP;
        }
        else{
            piece = BBISHOP;
        }
        break;

    case QUEEN:
        if(side == WHITE){
            piece = WQUEEN;
        }
        else{
            piece = BQUEEN;
        }
        break;
    
    case KING:
        if(side == WHITE){
            piece = WKING;
        }
        else{
            piece = BKING;
        }
        break;

    case NILL:
        if(side == WHITE){
            piece = EMPTY;
        }
        else{
            piece = EMPTY;
        }
        break;
    
    default:
        break;
    }

    return piece;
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
    }
    else{
        new_board.board[rank1][file1] = EMPTY;
        new_board.board[rank2][file2] = board[rank1][file1];
        new_board.sideToMove = BoardUtils::oppositeColor(board[rank1][file1]);
    }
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
    if(board[rank1][file1] == WROOK){
        if(rank1 == 7 && file1 == 7){
            new_board.castlingRights &= (~WHITE_KINGSIDE);
        }
        if(rank1 == 7 && file1 == 0){
            new_board.castlingRights &= (~WHITE_QUEENSIDE);
        }
    }
    if(board[rank1][file1] == BROOK){
        if(rank1 == 0 && file1 == 7){
            new_board.castlingRights &= (~BLACK_KINGSIDE);
        }
        if(rank1 == 0 && file1 == 0){
            new_board.castlingRights &= (~BLACK_QUEENSIDE);
        }
    }
    if(board[rank2][file2] == WROOK){
        if(rank2 == 7 && file2 == 7){
            new_board.castlingRights &= (~WHITE_KINGSIDE);
        }
        if(rank2 == 7 && file2 == 0){
            new_board.castlingRights &= (~WHITE_QUEENSIDE);
        }
    }
    if(board[rank2][file2] == BROOK){
        if(rank2 == 0 && file2 == 7){
            new_board.castlingRights &= (~BLACK_KINGSIDE);
        }
        if(rank2 == 0 && file2 == 0){
            new_board.castlingRights &= (~BLACK_QUEENSIDE);
        }
    }
    if(BoardUtils::what_piece(board[rank1][file1]) == PAWN && (rank2 - rank1 == 2 || rank1 - rank2 == 2)){
        new_board.enPassantSquare = BoardUtils::toSquare((rank2 + rank1)/2, file1);
    }
    return new_board;
}

bool Board::isLegalMove(const Move& move){

    if(move.isCastle && move.isEnPassant) return false;

    if(move.isCastle && move.promotion != NILL) return false;

    if(move.promotion != NILL && move.isEnPassant) return false;

    int file1 = move.from%8, rank1 = move.from/8, file2 = move.to%8, rank2 = move.to/8;
    
    if(!isValid(rank1, file1)) return false;
    if(!isValid(rank2, file2)) return false;

    if(BoardUtils::whatColor(board[rank1][file1]) != sideToMove) return false;

    if(!BoardUtils::isChessPiece(board[rank1][file1])) return false;
    if(BoardUtils::isChessPiece(board[rank2][file2]) && BoardUtils::isSameColor(board[rank1][file1], board[rank2][file2])) return false;

    if(move.isCastle && !isLegalCastle(move)) return false;
    if(move.isEnPassant && !isLegalEnPassant(move)) return false; 
    if(move.promotion != NILL && !isLegalPromotion(move)) return false;

    if(BoardUtils::what_piece(board[rank1][file1]) == PAWN && move.promotion == NILL && (rank2 == 0 || rank2 == 7)) return false;

    Board new_board = movePiece(move);

    switch (BoardUtils::what_piece(board[rank1][file1]))
    {
    case ROOK:
        std::cout << "Illegal Rook Move" << "\n";
        if(!Board::isLegalMoveRook(move)) return false;
        break;
    
    case BISHOP:
        std::cout << "Illegal Rook Move" << "\n";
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
        if(!move.isEnPassant && file1 != file2 && !BoardUtils::isChessPiece(board[rank2][file2])) return false;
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
            else if(BoardUtils::isChessPiece(board[rank+i][file+j]) && !BoardUtils::isSameColor(board[rank][file], board[rank+i][file+j])){
                moves.push_back(Move(pos, BoardUtils::toSquare(rank+i,file+j), promotion, isEnPassant, isCastle));
            }
        }
    }
    if(!castling_moves.empty()){
        moves.insert(moves.begin(), castling_moves.begin(), castling_moves.end());
    }
    return moves;
}

std::vector<Move> Board::generateMovesPawn(const Square& pos, const Color& side) {
    std::vector<Move> moves;

    int file = pos % 8;
    int rank = pos / 8;

    int dr = (side == WHITE) ? -1 : 1;
    int promotionRank = (side == WHITE) ? 0 : 7;
    int startRank = (side == WHITE) ? 6 : 1;

    for(int i = -1;i<=1;i++){
        if(i == 0) continue;
        int rank_new = rank + dr;
        int file_new = file + i;
        if(isValid(rank_new, file_new) && BoardUtils::isChessPiece(board[rank_new][file_new]) && !BoardUtils::isSameColor(board[rank][file], board[rank_new][file_new])){
            if(rank_new == promotionRank){
                std::vector<Move> promotionMoves = BoardUtils::promotionGenerations(pos, BoardUtils::toSquare(rank_new, file_new));
                moves.insert(moves.end(), promotionMoves.begin(), promotionMoves.end());
            } 
            else {
                moves.push_back(Move(pos, BoardUtils::toSquare(rank_new, file_new), NILL, false, false));
            }
        }
        else if(isValidIndex(rank_new, file_new) && enPassantSquare != NO_SQUARE && enPassantSquare == BoardUtils::toSquare(rank_new, file_new)){
            moves.push_back(Move(pos, BoardUtils::toSquare(rank_new, file_new), NILL, true, false));
        }
    }
    if(isValidIndex(rank + dr, file) && !BoardUtils::isChessPiece(board[rank + dr][file])){
        if(rank + dr == promotionRank){
            std::vector<Move> promotionMoves = BoardUtils::promotionGenerations(pos, BoardUtils::toSquare(rank + dr, file));
            moves.insert(moves.end(), promotionMoves.begin(), promotionMoves.end());
        } else {
            moves.push_back(Move(pos, BoardUtils::toSquare(rank + dr, file), NILL, false, false));
        }
        if(rank == startRank && isValidIndex(rank + 2 * dr, file) && !BoardUtils::isChessPiece(board[rank + dr][file]) && !BoardUtils::isChessPiece(board[rank + 2 * dr][file])){
            moves.push_back(Move(pos, BoardUtils::toSquare(rank + 2 * dr, file), NILL, false, false));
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

std::vector<Move> Board::generateLegalMovesForSquare(int row, int col){
    std::vector<Move> Moves = generateMovesPiece(BoardUtils::toSquare(row, col));
    std::vector<Move> ValidMoves;
    for(int i = 0;i<Moves.size();i++){
        if(isLegalMove(Moves[i])) ValidMoves.push_back(Moves[i]);
    }
    return ValidMoves;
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