#include "MediumStrategy.h"
#include "RandomStrategy.h"

std::pair<int, int> MediumStrategy::findWinningMove(const Board& board, char symbol) const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.isCellEmpty(i, j)) {
                Board temp = board;
                temp.placeMark(i, j, symbol);
                if (temp.checkWinner() == symbol) {
                    return std::make_pair(i, j);
                }
            }
        }
    }
    return std::make_pair(-1, -1);
}

std::pair<int, int> MediumStrategy::chooseMove(const Board& board, char symbol) {
    std::pair<int, int> move = findWinningMove(board, symbol);
    if (move.first != -1) {
        return move;
    }

    char opponent = (symbol == 'X') ? 'O' : 'X';
    move = findWinningMove(board, opponent);
    if (move.first != -1) {
        return move;
    }

    RandomStrategy randomStrategy;
    return randomStrategy.chooseMove(board, symbol);
}