#include "HumanPlayer.h"
#include <iostream>
#include <limits>

HumanPlayer::HumanPlayer(char symbol) : Player(symbol) {}

std::pair<int, int> HumanPlayer::chooseMove(const Board& board) {
    int position;

    // Keep asking until the input is a number from 1 to 9 pointing to an empty cell.
    while (true) {
        std::cout << "Player " << symbol << ", enter position (1-9): ";

        // If the user typed letters instead of a number, reading fails.
        // Clear the error state and discard the bad input so the loop can continue.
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

        // Convert the position (1-9) to a row and column (0-2).
        // Example: 5 -> (4 / 3, 4 % 3) = row 1, column 1 (the center).
        int row = (position - 1) / 3;
        int col = (position - 1) % 3;

        if (!board.isCellEmpty(row, col)) {
            std::cout << "That cell is already taken.\n";
            continue;
        }

        return std::make_pair(row, col);
    }
}
