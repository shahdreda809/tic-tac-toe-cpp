#ifndef PLAYER_H
#define PLAYER_H

#include <utility>
#include "Board.h"

// Player: abstract base class for every kind of player.
// It cannot be instantiated because chooseMove is pure virtual (abstraction).
// Game works only with Player pointers, so it treats humans and computers
// the same way (polymorphism).
class Player {
protected:
    // The player's mark ('X' or 'O'). Protected so derived classes can read it.
    char symbol;

public:
    Player(char symbol);

    // Virtual destructor: deleting a derived object through a Player pointer
    // must run the derived destructor too.
    virtual ~Player() {}

    // Returns the chosen move as (row, col). Each subclass decides how.
    // The board is passed by const reference: a player may look but not change it.
    virtual std::pair<int, int> chooseMove(const Board& board) = 0;

    char getSymbol() const;
};

#endif
