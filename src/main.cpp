#include "Board.h"
#include <iostream>

int main() {
    Board board;

    board.placeMark(0, 0, 'X');
    board.placeMark(1, 1, 'X');
    board.placeMark(2, 2, 'X');
    board.placeMark(0, 1, 'O');

    board.display();

    std::cout << "Winner: " << board.checkWinner() << "\n";
    std::cout << "Full: " << board.isFull() << "\n";
    std::cout << "Place on taken cell: " << board.placeMark(0, 0, 'O') << "\n";

    return 0;
}