#ifndef MINIMAXSTRATEGY_H
#define MINIMAXSTRATEGY_H

#include "Strategy.h"

class MinimaxStrategy : public Strategy {
private:
    int minimax(Board board, char symbol, bool isMaximizing, int depth) const;

public:
    std::pair<int, int> chooseMove(const Board& board, char symbol) override;
};

#endif