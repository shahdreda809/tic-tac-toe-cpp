#ifndef PLAYER_H
#define PLAYER_H

#include <utility>
#include "Board.h"

class Player {
protected:
    char symbol;

public:
    Player(char symbol);
    virtual ~Player() {}
    virtual std::pair<int, int> chooseMove(const Board& board) = 0;
    char getSymbol() const;
};

#endif