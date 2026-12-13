#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "Player.h"

// HumanPlayer: a player whose moves come from the keyboard.
class HumanPlayer : public Player {
public:
    HumanPlayer(char symbol);

    // Asks for a position (1-9) until the user enters a valid, free cell.
    std::pair<int, int> chooseMove(const Board& board) override;
};

#endif
