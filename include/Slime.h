#pragma once

#include <QObject>
#include <QtConcurrent>
#include <QFuture>
#include <QFutureWatcher>
#include "Game.h"
#include "Engine.h"
#include "Evaluation.h"

class Slime : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString boardState READ getBoardState NOTIFY boardChanged)
    Q_PROPERTY(bool isThinking READ isThinking NOTIFY thinkingChanged)
    Game game;
    QFutureWatcher<Move> aiWatcher;
    bool thinking = false;

signals:
    void boardChanged(QString board);
    void thinkingChanged(bool thinking);

public:
    
    explicit Slime(QObject* parent = nullptr) : QObject(parent) {
        connect(
            &aiWatcher,
            &QFutureWatcher<Move>::finished,
            this,
            [this]() {
                Move bestMove = aiWatcher.result();

                game.makeMove(bestMove);

                thinking = false;

                emit boardChanged(this->getBoardState());
                emit thinkingChanged(false);
            }
        );
    }

    Q_INVOKABLE int add(int a, int b) {
        return a + b;
    }

    QString getBoardState() const {
        QString boardState;

        for (const auto& row : game.board.board) {
            for (const auto& piece : row) {
                boardState += QString::number(
                    static_cast<int>(piece)
                ).rightJustified(2, '0');
            }
        }

        return boardState;
    }
    

    Q_INVOKABLE bool isValid(int from, int to, int pieceType){
        int fromRow = from/8, fromCol = from%8, toRow = to/8, toCol = to%8;
        Square from_sq = BoardUtils::toSquare(fromRow, fromCol), to_sq = BoardUtils::toSquare(toRow, toCol);
        bool isEnpassant = false, isCastle = false;
        PieceType promotion = PieceType::NILL;
        if(game.board.board[fromRow][fromCol] == BPAWN){
            if(fromRow == 6 && toRow == 7 && pieceType != PieceType::NILL){
                promotion = PieceType(pieceType);
            }
            if(fromRow == 4 && toRow == 5 && !BoardUtils::isChessPiece(game.board.board[toRow][toCol]) && toCol != fromCol){
                isEnpassant = true;
            }
        }
        else if(game.board.board[fromRow][fromCol] == WPAWN){
            if(fromRow == 1 && toRow == 0 && pieceType != PieceType::NILL){
                promotion = PieceType(pieceType);
            }
            if(fromRow == 3 && toRow == 2 && !BoardUtils::isChessPiece(game.board.board[toRow][toCol]) && toCol != fromCol){
                isEnpassant = true;
            }
        }
        else if(game.board.board[fromRow][fromCol] == BKING){
            if(fromRow == 7 && toRow == 7 && fromCol == 4 && (toCol == 6 || toCol == 1)){
                isCastle = true;
            }
        }
        else if(game.board.board[fromRow][fromCol] == WKING){
            if(fromRow == 0 && toRow == 0 && fromCol == 4 && (toCol == 6 || toCol == 1)){
                isCastle = true;
            }
        }
        Move move(from_sq, to_sq, promotion, isEnpassant, isCastle);

        return game.board.isLegalMove(move);
    }

    Q_INVOKABLE void moveStuff(int from, int to, int pieceType, bool isAI) {
        if (thinking)
            return;

        if (from < 0 || from >= 64 || to < 0 || to >= 64)
            return;
        int fromRow = from/8, fromCol = from%8, toRow = to/8, toCol = to%8;
        Square from_sq = BoardUtils::toSquare(fromRow, fromCol), to_sq = BoardUtils::toSquare(toRow, toCol);
        bool isEnpassant = false, isCastle = false;
        PieceType promotion = PieceType::NILL;
        if(game.board.board[fromRow][fromCol] == BPAWN){
            if(fromRow == 6 && toRow == 7 && pieceType != PieceType::NILL){
                promotion = PieceType(pieceType);
            }
            if(fromRow == 4 && toRow == 5 && !BoardUtils::isChessPiece(game.board.board[toRow][toCol]) && toCol != fromCol){
                isEnpassant = true;
            }
        }
        else if(game.board.board[fromRow][fromCol] == WPAWN){
            if(fromRow == 1 && toRow == 0 && pieceType != PieceType::NILL){
                promotion = PieceType(pieceType);
            }
            if(fromRow == 3 && toRow == 2 && !BoardUtils::isChessPiece(game.board.board[toRow][toCol]) && toCol != fromCol){
                isEnpassant = true;
            }
        }
        else if(game.board.board[fromRow][fromCol] == WKING){
            if(fromRow == 7 && toRow == 7 && fromCol == 4 && (toCol == 6 || toCol == 2)){
                isCastle = true;
                std::cout << "Castle move detected for White King from " << from << " to " << to << std::endl;
            }
        }
        else if(game.board.board[fromRow][fromCol] == BKING){
            if(fromRow == 0 && toRow == 0 && fromCol == 4 && (toCol == 6 || toCol == 2)){
                isCastle = true;
                std::cout << "Castle move detected for White King from " << from << " to " << to << std::endl;
            }
        }
        Move move(from_sq, to_sq, promotion, isEnpassant, isCastle);

        if (!game.board.isLegalMove(move)) {
            std::cout << "Illegal move attempted: " << from << " to " << to << std::endl;
            std::cout << "Board state: " << getBoardState().toStdString() << std::endl;
            return;
        }
        
        game.makeMove(move);

        emit boardChanged(this->getBoardState());

        if(isAI){
            playAI();
        }

    }

    Q_INVOKABLE void playAI() {
        if (thinking)
            return;

        thinking = true;
        emit thinkingChanged(true);

        auto boardCopy = game;

        QFuture<Move> future = QtConcurrent::run(
            [boardCopy]() mutable -> Move {
                try {
                    Engine engine(
                        boardCopy,
                        Evaluation::evaluatePieceSquareTables
                    );

                    return engine.bestMove(3);
                }
                catch (const std::exception& e) {
                    std::cerr << "AI ERROR: "
                            << e.what() << std::endl;
                    throw;
                }
            }
        );

        aiWatcher.setFuture(future);
    }

    bool isThinking() const {
        return thinking;
    }

    Q_INVOKABLE void resetGame() {
        game = Game();
        aiWatcher.cancel();
        thinking = false;
        emit boardChanged(this->getBoardState());
    }

};