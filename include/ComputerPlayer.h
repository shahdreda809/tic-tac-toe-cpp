#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"
#include "Strategy.h"

// ComputerPlayer: a player that delegates its move choice to a Strategy.
// It holds a pointer to the Strategy base class, so it works with any
// difficulty level without knowing which one it is using.
class ComputerPlayer : public Player {
private:
    // Owned by this object: deleted in the destructor and in setStrategy.
    Strategy* strategy;

public:
    ComputerPlayer(char symbol, Strategy* strategy);

    // Deletes the strategy this player owns.
    ~ComputerPlayer() override;

    // Asks the current strategy for a move.
    std::pair<int, int> chooseMove(const Board& board) override;

    // Replaces the strategy (for example to change the difficulty).
    void setStrategy(Strategy* newStrategy);
};

#endif
