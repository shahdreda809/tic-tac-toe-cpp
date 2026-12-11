#include "Board.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "RandomStrategy.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Board board;
    HumanPlayer humanPlayer('X');
    ComputerPlayer computerPlayer('O', new RandomStrategy());

    Player* player1 = &humanPlayer;
    Player* player2 = &computerPlayer;
    Player* current = player1;

    for (int i = 0; i < 4; i++) {
        board.display();
        std::pair<int, int> move = current->chooseMove(board);
        board.placeMark(move.first, move.second, current->getSymbol());
        current = (current == player1) ? player2 : player1;
    }

    board.display();
    return 0;
}