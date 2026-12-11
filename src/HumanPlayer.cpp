#include "HumanPlayer.h"
#include <iostream>
#include <limits>

HumanPlayer::HumanPlayer(char symbol) : Player(symbol) {}

std::pair<int, int> HumanPlayer::chooseMove(const Board& board) {
    int position;
    while (true) {
        std::cout << "Player " << symbol << ", enter position (1-9): ";

        if (!(std::cin >> position)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (position < 1 || position > 9) {
            std::cout << "Position must be between 1 and 9.\n";
            continue;
        }

        int row = (position - 1) / 3;
        int col = (position - 1) % 3;

        if (!board.isCellEmpty(row, col)) {
            std::cout << "That cell is already taken.\n";
            continue;
        }

        return std::make_pair(row, col);
    }
}