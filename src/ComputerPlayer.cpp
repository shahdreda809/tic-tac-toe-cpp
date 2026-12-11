#include "ComputerPlayer.h"

ComputerPlayer::ComputerPlayer(char symbol, Strategy* strategy)
    : Player(symbol), strategy(strategy) {}

ComputerPlayer::~ComputerPlayer() {
    delete strategy;
}

std::pair<int, int> ComputerPlayer::chooseMove(const Board& board) {
    return strategy->chooseMove(board, symbol);
}

void ComputerPlayer::setStrategy(Strategy* newStrategy) {
    delete strategy;
    strategy = newStrategy;
}