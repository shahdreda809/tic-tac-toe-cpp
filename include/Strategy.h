#ifndef STRATEGY_H
#define STRATEGY_H

#include <utility>
#include "Board.h"

class Strategy {
public:
    virtual ~Strategy() {}
    virtual std::pair<int, int> chooseMove(const Board& board, char symbol) = 0;
};

#endif