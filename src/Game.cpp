#include "Game.h"
#include <iostream>
#include <limits>

Game::Game(Player* player1, Player* player2)
    : player1(player1), player2(player2), currentPlayer(player1),
      score1(0), score2(0), draws(0) {}

void Game::switchTurn() {
    currentPlayer = (currentPlayer == player1) ? player2 : player1;
}

void Game::playRound() {
    // Every round starts with an empty board and player1 to move.
    board.reset();
    currentPlayer = player1;

    while (true) {
        board.display();

        // Polymorphism: the same call works for human and computer players.
        std::pair<int, int> move = currentPlayer->chooseMove(board);
        board.placeMark(move.first, move.second, currentPlayer->getSymbol());

        // Show the move as a position from 1 to 9.
        std::cout << "Player " << currentPlayer->getSymbol()
                  << " played position " << (move.first * 3 + move.second + 1) << "\n\n";

        // Check for a winner first: if the last move wins, it counts as a win
        // even when the board is now full.
        char winner = board.checkWinner();
        if (winner != ' ') {
            board.display();
            std::cout << "Player " << winner << " wins!\n";
            if (winner == player1->getSymbol()) {
                score1++;
            } else {
                score2++;
            }
            return;
        }

        // No winner and no empty cell left: the round is a draw.
        if (board.isFull()) {
            board.display();
            std::cout << "It's a draw!\n";
            draws++;
            return;
        }

        switchTurn();
    }
}

void Game::showScore() const {
    std::cout << "Score - Player " << player1->getSymbol() << ": " << score1
              << " | Player " << player2->getSymbol() << ": " << score2
              << " | Draws: " << draws << "\n";
}

void Game::resetScore() {
    score1 = 0;
    score2 = 0;
    draws = 0;
}

void Game::play() {
    bool running = true;

    while (running) {
        playRound();
        showScore();

        // Ask until the user enters a valid menu option (1-3).
        int choice = 0;
        while (choice < 1 || choice > 3) {
            std::cout << "1. New round\n2. Reset score and play\n3. Quit\nChoose: ";
            if (!(std::cin >> choice)) {
                // Non-numeric input: clear the error and discard the bad characters.
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                choice = 0;
            }
        }

        if (choice == 2) {
            resetScore();
            showScore();
        } else if (choice == 3) {
            running = false;
        }
    }
}
