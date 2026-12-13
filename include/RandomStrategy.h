#ifndef RANDOMSTRATEGY_H
#define RANDOMSTRATEGY_H

#include "Strategy.h"

// RandomStrategy (Easy): plays a random empty cell.
class RandomStrategy : public Strategy {
public:
    std::pair<int, int> chooseMove(const Board& board, char symbol) override;
};

#endif
