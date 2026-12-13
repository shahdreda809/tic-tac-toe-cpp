#ifndef MINIMAXSTRATEGY_H
#define MINIMAXSTRATEGY_H

#include "Strategy.h"

// MinimaxStrategy (Hard): tries every possible continuation of the game and
// picks the move with the best guaranteed result, so it never loses.
// See docs/minimax_explanation.md for a full explanation.
class MinimaxStrategy : public Strategy {
private:
    // Returns the score of a position from the point of view of 'symbol'.
    //   isMaximizing: true when it is 'symbol's turn, false for the opponent
    //   depth:        number of moves played since the search started
    // The board is passed by value so each recursive call works on its own copy.
    int minimax(Board board, char symbol, bool isMaximizing, int depth) const;

public:
    std::pair<int, int> chooseMove(const Board& board, char symbol) override;
};

#endif
