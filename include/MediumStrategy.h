#ifndef MEDIUMSTRATEGY_H
#define MEDIUMSTRATEGY_H

#include "Strategy.h"

// MediumStrategy (Medium): wins if it can, otherwise blocks the opponent's
// winning move, otherwise plays randomly.
class MediumStrategy : public Strategy {
private:
    // Returns a cell where 'symbol' would win immediately,
    // or (-1, -1) if there is no such cell.
    std::pair<int, int> findWinningMove(const Board& board, char symbol) const;

public:
    std::pair<int, int> chooseMove(const Board& board, char symbol) override;
};

#endif
