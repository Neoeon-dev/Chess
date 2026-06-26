#include "Evaluation.h"

Score Evaluation::PieceScore[15] = {
    0, 0, 20, 20, 100, 100, 80, 80, 60, 60, 500, 500, 0, 0, 0
};

Score Evaluation::knightScore[64] = {
    -50,-40,-30,-30,-30,-30,-40,-50,
    -40,-20,  0,  5,  5,  0,-20,-40,
    -30,  5, 10, 15, 15, 10,  5,-30,
    -30,  0, 15, 20, 20, 15,  0,-30,
    -30,  5, 15, 20, 20, 15,  5,-30,
    -30,  0, 10, 15, 15, 10,  0,-30,
    -40,-20,  0,  0,  0,  0,-20,-40,
    -50,-40,-30,-30,-30,-30,-40,-50
};

Score Evaluation::evaluateNormal(const Game& game){
    Score whiteScore = 0, blackScore = 0, score = 0;

    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            if(BoardUtils::isChessPiece(game.board.board[i][j])){
                if(BoardUtils::whatColor(game.board.board[i][j]) == WHITE){
                    whiteScore += PieceScore[game.board.board[i][j]];
                }
                else{
                    blackScore += PieceScore[game.board.board[i][j]];
                }
                if(game.board.board[i][j] == WKNIGHT){
                    whiteScore += 1000*knightScore[i*8 + j];
                }
                else{
                    blackScore += 1000*knightScore[i*8+j];
                }
            }
        }
    }
    if(const_cast<Game&>(game).board.ischeck(game.board.sideToMove)){
        score -= 2000;
    }
    if(const_cast<Game&>(game).board.ischeckmate()){
        score -= CHECKMATE;
    }
    if(const_cast<Game&>(game).board.isstalemate()){
        score -= CHECKMATE/2;
    }
    for(int i = 0;i<8;i++){
        if(BoardUtils::whatColor(game.board.board[4][i]) == game.board.sideToMove) score += 100*(game.board.board[4][i]);
        if(BoardUtils::whatColor(game.board.board[5][i]) == game.board.sideToMove) score += 100*(game.board.board[5][i]);
        if(BoardUtils::whatColor(game.board.board[6][i]) == game.board.sideToMove) score += 100*(game.board.board[6][i]);

    }
    if(game.board.sideToMove == WHITE){
        return whiteScore - blackScore + score;
        }
    else{
        return blackScore - whiteScore;
    }
}