#include "Board.h"
#include "MediumStrategy.h"
#include <iostream>

int main() {
    MediumStrategy strategy;

    Board winBoard;
    winBoard.placeMark(0, 0, 'X');
    winBoard.placeMark(2, 2, 'X');
    winBoard.placeMark(1, 0, 'O');
    winBoard.placeMark(1, 1, 'O');
    std::pair<int, int> move = strategy.chooseMove(winBoard, 'O');
    std::cout << "Win test: " << move.first << "," << move.second << " (expected 1,2)\n";

    Board blockBoard;
    blockBoard.placeMark(0, 0, 'X');
    blockBoard.placeMark(0, 1, 'X');
    blockBoard.placeMark(2, 2, 'O');
    move = strategy.chooseMove(blockBoard, 'O');
    std::cout << "Block test: " << move.first << "," << move.second << " (expected 0,2)\n";

    return 0;
}