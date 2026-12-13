#ifndef STRATEGY_H
#define STRATEGY_H

#include <utility>
#include "Board.h"

// Strategy: interface that defines how the computer picks a move.
// Each difficulty level is a separate class that implements it (Strategy pattern),
// so the difficulty can change without modifying ComputerPlayer.
class Strategy {
public:
    // Virtual destructor so a strategy can be deleted through a Strategy pointer.
    virtual ~Strategy() {}

    // Returns the chosen move as (row, col) for the player using 'symbol'.
    virtual std::pair<int, int> chooseMove(const Board& board, char symbol) = 0;
};

#endif
