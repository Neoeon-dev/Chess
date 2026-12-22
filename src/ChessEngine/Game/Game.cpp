#include "Game.h"

Hashing Zorbist::table[14][64];
Hashing Zorbist::sideKey;
Hashing Zorbist::castleKeys[16];
Hashing Zorbist::epKeys[8];

void Zorbist::init(){
    std::mt19937_64 rng(123456789);

    for(int p = 0; p < 14; p++)
        for(int sq = 0; sq < 64; sq++)
            table[p][sq] = rng();

    sideKey = rng();

    for(int i = 0; i < 16; i++)
        castleKeys[i] = rng();

    for(int i = 0; i < 8; i++)
        epKeys[i] = rng();
}

Hashing Zorbist::hashGen(const Board& board){
    Hashing hash = 0;
    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            if(BoardUtils::isChessPiece(board.board[i][j])) hash ^= table[board.board[i][j]][(i*8) + j];
        }
    }

    hash ^= castleKeys[board.castlingRights];

    if(board.sideToMove == BLACK){
        hash ^= sideKey;
    }

    if(board.enPassantSquare != NO_SQUARE){
        int file = board.enPassantSquare%8;
        hash ^= epKeys[file];
    }

    return hash;
}

void Zorbist::hashUpdate(Hashing& hash, const Board& board, const MoveState& moveState){
    int rank1 = moveState.move.from/8, file1 = moveState.move.from%8, rank2 = moveState.move.to/8, file2 = moveState.move.to%8;
    if(BoardUtils::isChessPiece(moveState.CapturedPiece)){
        if(moveState.move.isEnPassant){
            hash ^= table[moveState.CapturedPiece][BoardUtils::toSquare(rank1, file2)];
        }
        else{
            hash ^= table[moveState.CapturedPiece][moveState.move.to];
        }
    }

    hash ^= table[moveState.MovedPiece][moveState.move.from];

    if(moveState.move.promotion != NILL){
        Pieces piece = BoardUtils::convert(moveState.move.promotion, (board.sideToMove == WHITE)?BLACK:WHITE);
        hash ^= table[piece][moveState.move.to];
    }
    else if(moveState.move.isCastle){
        Pieces piece = BoardUtils::convert(ROOK, (board.sideToMove == WHITE)?BLACK:WHITE);
        hash ^= table[piece][moveState.oldPosCastlingRook];
        hash ^= table[piece][moveState.newPosCastlingRook];
        hash ^= table[moveState.MovedPiece][moveState.move.to];
    }
    else{
        hash ^= table[moveState.MovedPiece][moveState.move.to];
    }

    hash ^= sideKey;

    hash ^= castleKeys[moveState.oldcastlingRights];

    hash ^= castleKeys[board.castlingRights];

    if(moveState.oldEnpassantSquare != NO_SQUARE){
        hash ^= epKeys[moveState.oldEnpassantSquare%8];
    }

    if(board.enPassantSquare != NO_SQUARE){
        hash ^= epKeys[board.enPassantSquare%8];
    }
}

Game::Game(){
    this->board = Board();
    this->prev_moves = std::vector<MoveState>();
    this->hash = 0;
    this->halfMoves = 0;
}

Game::Game(Board board, std::vector<MoveState> prev_moves, Hashing hash, int halfMoves){
    this->board = board;
    this->prev_moves = prev_moves;
    this->hash = hash;
    this->halfMoves = halfMoves;
}

void Game::reversemove(const MoveState& moveState){
    int rank1 = moveState.move.from/8, file1 = moveState.move.from%8, rank2 = moveState.move.to/8,file2 = moveState.move.to%8;
    if(moveState.MovedPiece == WKING){
        board.WhiteKing = moveState.move.from;
    }
    if(moveState.MovedPiece == BKING){
        board.BlackKing = moveState.move.from;
    }
    if(moveState.move.isCastle){
        int rook_rank1 = moveState.oldPosCastlingRook/8, rook_file1 = moveState.oldPosCastlingRook%8, rook_rank2 = moveState.newPosCastlingRook/8, rook_file2 = moveState.newPosCastlingRook%8;
        board.board[rank1][file1] = moveState.MovedPiece;
        board.board[rank2][file2] = EMPTY;
        board.board[rook_rank1][rook_file1] = BoardUtils::convert(ROOK, (board.sideToMove == WHITE)?BLACK:WHITE);
        board.board[rook_rank2][rook_file2] = EMPTY;
        return;
    }
    if(moveState.move.isEnPassant){
        board.board[rank1][file2] = moveState.CapturedPiece;
        board.board[rank1][file1] = moveState.MovedPiece;
        board.board[rank2][file2] = EMPTY;
        return;
    }
    board.board[rank1][file1] = moveState.MovedPiece;
    board.board[rank2][file2] = moveState.CapturedPiece;
    return;
}

int Game::makeMove(const Move& move){
    if(!board.isLegalMove(move)) return 0;
    int rank1 = move.from/8, file1 = move.from%8, rank2 = move.to/8, file2 = move.to%8;
    MoveState moveState = MoveState();
    moveState.move = move;
    if (move.isEnPassant) {
        moveState.CapturedPiece = board.board[rank1][file2];
    } else {
        moveState.CapturedPiece = board.board[rank2][file2];
    }
    moveState.MovedPiece = board.board[rank1][file1];
    moveState.oldcastlingRights = board.castlingRights;
    moveState.oldEnpassantSquare = board.enPassantSquare;
    moveState.oldHalfMove = halfMoves;
    moveState.oldhash = hash;
    if(move.isCastle){
        if(board.sideToMove == WHITE){
            if(file2 == 6){
                moveState.oldPosCastlingRook = BoardUtils::toSquare(7, 7);
                moveState.newPosCastlingRook = BoardUtils::toSquare(7, 5);
            }
            else{
                moveState.oldPosCastlingRook = BoardUtils::toSquare(7, 0);
                moveState.newPosCastlingRook = BoardUtils::toSquare(7, 3);
            }
        }
        else{
            if(file2 == 6){
                moveState.oldPosCastlingRook = BoardUtils::toSquare(0, 7);
                moveState.newPosCastlingRook = BoardUtils::toSquare(0, 5);
            }
            else{
                moveState.oldPosCastlingRook = BoardUtils::toSquare(0, 0);
                moveState.newPosCastlingRook = BoardUtils::toSquare(0, 3);
            }
        }
    }
    if(moveState.CapturedPiece != EMPTY){
        halfMoves = 0;
    }
    else{
        halfMoves++;
    }
    board = board.movePiece(move);
    prev_moves.push_back(moveState);
    return 1;
}

int Game::undoMove(){
    if(prev_moves.size() == 0) return 0;

    MoveState prev = prev_moves[prev_moves.size() - 1];

    prev_moves.pop_back();

    int rank1 = prev.move.from/8, file1 = prev.move.from%8, rank2 = prev.move.to/8, file2 = prev.move.to%8;

    reversemove(prev);

    board.castlingRights = prev.oldcastlingRights;
    board.enPassantSquare = prev.oldEnpassantSquare;
    board.sideToMove = BoardUtils::whatColor(prev.MovedPiece);
    halfMoves = prev.oldHalfMove;
    hash = prev.oldhash;
    
    return 1;
}

std::vector<Move> Game::generateMoves(){
    std::vector<Move> moves;
    moves = board.generateValidMoves();
    return moves;
}

void Game::setMode(AppState state){
    appState = state;
}

void Game::makePlayerMove(const Move& move){
    if(appState == PLAYERTOAI){
        makeMove(move);
        makeAIMove();
    }
    else if(appState == PLAYERTOPLAYER){
        makeMove(move);
    }
}