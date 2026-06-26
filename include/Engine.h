#include "Evaluation.h"
#include <functional>

class Engine{
public:
    Game game;
    std::function<Score(const Game&)> evaluate;

    Engine();

    Engine(Game, std::function<Score(const Game&)>);

    Score NegaMax(Game&, int, int, Score, Score);

    Move bestMove(int depth);

};