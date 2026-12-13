#include "ComputerPlayer.h"

ComputerPlayer::ComputerPlayer(char symbol, Strategy* strategy)
    : Player(symbol), strategy(strategy) {}

ComputerPlayer::~ComputerPlayer() {
    delete strategy;
}

std::pair<int, int> ComputerPlayer::chooseMove(const Board& board) {
    // Polymorphism: the call runs whichever strategy this player currently holds.
    return strategy->chooseMove(board, symbol);
}

void ComputerPlayer::setStrategy(Strategy* newStrategy) {
    // Free the old strategy first to avoid a memory leak.
    delete strategy;
    strategy = newStrategy;
}
