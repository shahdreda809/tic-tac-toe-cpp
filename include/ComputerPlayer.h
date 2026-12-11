#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"
#include "Strategy.h"

class ComputerPlayer : public Player {
private:
    Strategy* strategy;

public:
    ComputerPlayer(char symbol, Strategy* strategy);
    ~ComputerPlayer() override;
    std::pair<int, int> chooseMove(const Board& board) override;
    void setStrategy(Strategy* newStrategy);
};

#endif