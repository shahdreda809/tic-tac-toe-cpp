#include "Board.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include "TestUtils.h"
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

    RandomStrategy randomStrategy;
    MediumStrategy mediumStrategy;
    MinimaxStrategy minimaxStrategy;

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

    Board winBoard;
    winBoard.placeMark(0, 0, 'X');
    winBoard.placeMark(2, 2, 'X');
    winBoard.placeMark(1, 0, 'O');
    winBoard.placeMark(1, 1, 'O');
    move = mediumStrategy.chooseMove(winBoard, 'O');
    check("Medium takes the winning move", move.first == 1 && move.second == 2);
    move = minimaxStrategy.chooseMove(winBoard, 'O');
    check("Minimax takes the winning move", move.first == 1 && move.second == 2);

    Board blockBoard;
    blockBoard.placeMark(0, 0, 'X');
    blockBoard.placeMark(0, 1, 'X');
    blockBoard.placeMark(2, 2, 'O');
    move = mediumStrategy.chooseMove(blockBoard, 'O');
    check("Medium blocks the opponent", move.first == 0 && move.second == 2);
    move = minimaxStrategy.chooseMove(blockBoard, 'O');
    check("Minimax blocks the opponent", move.first == 0 && move.second == 2);

    Board bothBoard;
    bothBoard.placeMark(0, 0, 'X');
    bothBoard.placeMark(0, 1, 'X');
    bothBoard.placeMark(1, 0, 'O');
    bothBoard.placeMark(1, 1, 'O');
    move = mediumStrategy.chooseMove(bothBoard, 'O');
    check("Medium prefers winning over blocking", move.first == 1 && move.second == 2);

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

    char result = playGame(minimaxStrategy, minimaxStrategy);
    check("Minimax vs Minimax is a draw", result == ' ');

    return summary();
}