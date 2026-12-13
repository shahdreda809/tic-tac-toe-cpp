#include "Board.h"
#include "MinimaxStrategy.h"
#include "RandomStrategy.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

char playGame(Strategy& first, Strategy& second) {
    Board board;
    Strategy* strategies[2] = {&first, &second};
    char symbols[2] = {'X', 'O'};
    int turn = 0;

    while (board.checkWinner() == ' ' && !board.isFull()) {
        int idx = turn % 2;
        std::pair<int, int> move = strategies[idx]->chooseMove(board, symbols[idx]);
        board.placeMark(move.first, move.second, symbols[idx]);
        turn++;
    }
    return board.checkWinner();
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    MinimaxStrategy minimax;
    RandomStrategy random;

    Board winBoard;
    winBoard.placeMark(0, 0, 'X');
    winBoard.placeMark(2, 2, 'X');
    winBoard.placeMark(1, 0, 'O');
    winBoard.placeMark(1, 1, 'O');
    std::pair<int, int> move = minimax.chooseMove(winBoard, 'O');
    std::cout << "Win test: " << move.first << "," << move.second << " (expected 1,2)\n";

    Board blockBoard;
    blockBoard.placeMark(0, 0, 'X');
    blockBoard.placeMark(0, 1, 'X');
    blockBoard.placeMark(2, 2, 'O');
    move = minimax.chooseMove(blockBoard, 'O');
    std::cout << "Block test: " << move.first << "," << move.second << " (expected 0,2)\n";

    int losses = 0;
    for (int i = 0; i < 50; i++) {
        if (playGame(minimax, random) == 'O') {
            losses++;
        }
        if (playGame(random, minimax) == 'X') {
            losses++;
        }
    }
    std::cout << "Minimax losses vs Random in 100 games: " << losses << " (expected 0)\n";

    char result = playGame(minimax, minimax);
    std::cout << "Minimax vs Minimax: " << (result == ' ' ? "Draw" : "Win") << " (expected Draw)\n";

    return 0;
}