#include "Engine.h"

Engine::Engine(){
    this->game = Game();
    this->evaluate = [](const Game& game){
        return 1;
    };
}

Engine::Engine(Game game, std::function<Score(const Game&)> evaluate){
    this->game = game;
    this->evaluate = evaluate;
}

Score Engine::NegaMax(Game& board, int depth, int ply,
                     Score alpha, Score beta)
{
    if (board.board.ischeckmate())
        return -CHECKMATE + ply;

    if (board.board.isstalemate())
        return 0;

    if (depth <= 0)
        return evaluate(board);

    Score best = -(CHECKMATE * 2);

    auto moves = board.generateMoves();

    Color expectedSide = board.board.sideToMove;

    for (const Move& move : moves) {

        if (!board.makeMove(move))
            throw std::logic_error("Illegal move in NegaMax");

        Score score = -NegaMax(
            board, depth - 1, ply + 1, -beta, -alpha
        );

        if (!board.undoMove())
            throw std::logic_error("Undo failed in NegaMax");

        if (board.board.sideToMove != expectedSide)
            throw std::logic_error("Turn corrupted after undo");

        best = std::max(best, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta)
            break;
    }

    return best;
}

Move Engine::bestMove(int depth)
{
    if (depth < 1)
        throw std::invalid_argument("Depth must be positive");

    auto moves = game.generateMoves();

    if (moves.empty())
        throw std::runtime_error("No legal moves");

    Game new_game = game;

    Score best = -(CHECKMATE * 2);
    Score alpha = -(CHECKMATE * 2);
    Score beta = CHECKMATE * 2;

    int index = 0;

    Color expectedSide = new_game.board.sideToMove;

    for (int i = 0; i < moves.size(); i++) {

        if (!new_game.makeMove(moves[i]))
            throw std::logic_error("Illegal move in bestMove");

        Score score = -NegaMax(
            new_game, depth - 1, 1, -beta, -alpha
        );

        if (!new_game.undoMove())
            throw std::logic_error("Undo failed in bestMove");

        if (new_game.board.sideToMove != expectedSide)
            throw std::logic_error("Turn corrupted after undo");

        if (score > best) {
            best = score;
            index = i;
        }

        alpha = std::max(alpha, best);

        if (alpha >= beta)
            break;
    }

    return moves[index];
}

void Game::makeAIMove(){
    Engine engine(*this, Evaluation::evaluateNormal);
    Move best = engine.bestMove(6);
    makeMove(best);
}