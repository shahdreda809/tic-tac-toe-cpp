#include "MediumStrategy.h"
#include "RandomStrategy.h"

std::pair<int, int> MediumStrategy::findWinningMove(const Board& board, char symbol) const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.isCellEmpty(i, j)) {
                // Try the move on a copy so the real board is not changed.
                Board temp = board;
                temp.placeMark(i, j, symbol);
                if (temp.checkWinner() == symbol) {
                    return std::make_pair(i, j);
                }
            }
        }
    }
    // (-1, -1) means "no winning move found".
    return std::make_pair(-1, -1);
}

std::pair<int, int> MediumStrategy::chooseMove(const Board& board, char symbol) {
    // Priority 1: win if possible.
    std::pair<int, int> move = findWinningMove(board, symbol);
    if (move.first != -1) {
        return move;
    }

    // Priority 2: block the opponent. The cell where the opponent would win
    // is the cell we must take.
    char opponent = (symbol == 'X') ? 'O' : 'X';
    move = findWinningMove(board, opponent);
    if (move.first != -1) {
        return move;
    }

    // Priority 3: otherwise play a random empty cell (reuse RandomStrategy).
    RandomStrategy randomStrategy;
    return randomStrategy.chooseMove(board, symbol);
}
