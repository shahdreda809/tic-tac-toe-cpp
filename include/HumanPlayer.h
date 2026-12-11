#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "Player.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(char symbol);
    std::pair<int, int> chooseMove(const Board& board) override;
};

#endif