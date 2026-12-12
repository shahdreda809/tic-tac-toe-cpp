#ifndef MEDIUMSTRATEGY_H
#define MEDIUMSTRATEGY_H

#include "Strategy.h"

class MediumStrategy : public Strategy {
private:
    std::pair<int, int> findWinningMove(const Board& board, char symbol) const;

public:
    std::pair<int, int> chooseMove(const Board& board, char symbol) override;
};

#endif