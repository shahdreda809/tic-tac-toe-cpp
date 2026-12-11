#ifndef RANDOMSTRATEGY_H
#define RANDOMSTRATEGY_H

#include "Strategy.h"

class RandomStrategy : public Strategy {
public:
    std::pair<int, int> chooseMove(const Board& board, char symbol) override;
};

#endif