#include "Board.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include "TestUtils.h"
#include <cstdlib>
#include <ctime>

// Plays one full game between two strategies ('first' plays X, 'second' plays O).
// Returns the winning symbol, or a space (' ') for a draw.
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

// Tests for the three strategies.
int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    RandomStrategy randomStrategy;
    MediumStrategy mediumStrategy;
    MinimaxStrategy minimaxStrategy;

    // Random must find the only empty cell (the center).
    Board almostFull;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (i != 1 || j != 1) {
                almostFull.placeMark(i, j, 'X');
            }
        }
    }
    std::pair<int, int> move = randomStrategy.chooseMove(almostFull, 'O');
    check("Random picks the only empty cell", move.first == 1 && move.second == 1);

    // O has two in the middle row, so the winning move is (1, 2).
    Board winBoard;
    winBoard.placeMark(0, 0, 'X');
    winBoard.placeMark(2, 2, 'X');
    winBoard.placeMark(1, 0, 'O');
    winBoard.placeMark(1, 1, 'O');
    move = mediumStrategy.chooseMove(winBoard, 'O');
    check("Medium takes the winning move", move.first == 1 && move.second == 2);
    move = minimaxStrategy.chooseMove(winBoard, 'O');
    check("Minimax takes the winning move", move.first == 1 && move.second == 2);

    // X has two in the top row, so O must block at (0, 2).
    Board blockBoard;
    blockBoard.placeMark(0, 0, 'X');
    blockBoard.placeMark(0, 1, 'X');
    blockBoard.placeMark(2, 2, 'O');
    move = mediumStrategy.chooseMove(blockBoard, 'O');
    check("Medium blocks the opponent", move.first == 0 && move.second == 2);
    move = minimaxStrategy.chooseMove(blockBoard, 'O');
    check("Minimax blocks the opponent", move.first == 0 && move.second == 2);

    // Both players can win: Medium must win instead of blocking.
    Board bothBoard;
    bothBoard.placeMark(0, 0, 'X');
    bothBoard.placeMark(0, 1, 'X');
    bothBoard.placeMark(1, 0, 'O');
    bothBoard.placeMark(1, 1, 'O');
    move = mediumStrategy.chooseMove(bothBoard, 'O');
    check("Medium prefers winning over blocking", move.first == 1 && move.second == 2);

    // Minimax must never lose, whether it moves first or second.
    int minimaxLosses = 0;
    for (int i = 0; i < 20; i++) {
        if (playGame(minimaxStrategy, randomStrategy) == 'O') {
            minimaxLosses++;
        }
        if (playGame(randomStrategy, minimaxStrategy) == 'X') {
            minimaxLosses++;
        }
    }
    check("Minimax never loses to Random in 40 games", minimaxLosses == 0);

    // Perfect play from both sides always ends in a draw.
    char result = playGame(minimaxStrategy, minimaxStrategy);
    check("Minimax vs Minimax is a draw", result == ' ');

    return summary();
}
