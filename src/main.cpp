#include "Game.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>

// Asks for a number between low and high (inclusive) and keeps asking
// until the input is valid. Letters and out-of-range numbers are rejected.
int readChoice(const std::string& prompt, int low, int high) {
    int value;
    while (true) {
        std::cout << prompt;
        if (!(std::cin >> value)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        if (value < low || value > high) {
            std::cout << "Please choose a number between " << low << " and " << high << ".\n";
            continue;
        }
        return value;
    }
}

// Creates the strategy for the chosen difficulty (1 = Easy, 2 = Medium, 3 = Hard).
// The caller (ComputerPlayer) becomes the owner of the returned object.
Strategy* createStrategy(int difficulty) {
    if (difficulty == 1) {
        return new RandomStrategy();
    }
    if (difficulty == 2) {
        return new MediumStrategy();
    }
    return new MinimaxStrategy();
}

int main() {
    // Seed the random number generator once so the Easy and Medium
    // levels play differently in every run.
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::cout << "=== Tic-Tac-Toe ===\n";
    int mode = readChoice("1. Player vs Player\n2. Player vs Computer\nChoose mode: ", 1, 2);

    // 'first' moves first in every round. Both are Player pointers, so the
    // rest of the program does not care which kind of player they are.
    Player* first;
    Player* second;

    if (mode == 1) {
        first = new HumanPlayer('X');
        second = new HumanPlayer('O');
    } else {
        int difficulty = readChoice("1. Easy\n2. Medium\n3. Hard\nChoose difficulty: ", 1, 3);
        int symbolChoice = readChoice("1. X\n2. O\nChoose your symbol: ", 1, 2);
        int firstChoice = readChoice("1. You\n2. Computer\nWho moves first? ", 1, 2);

        char humanSymbol = (symbolChoice == 1) ? 'X' : 'O';
        char computerSymbol = (humanSymbol == 'X') ? 'O' : 'X';

        Player* human = new HumanPlayer(humanSymbol);
        Player* computer = new ComputerPlayer(computerSymbol, createStrategy(difficulty));

        // Whoever is passed first to Game moves first.
        if (firstChoice == 1) {
            first = human;
            second = computer;
        } else {
            first = computer;
            second = human;
        }
    }

    Game game(first, second);
    game.play();

    // main created the players, so main deletes them.
    // ComputerPlayer deletes its own strategy in its destructor.
    delete first;
    delete second;
    return 0;
}
