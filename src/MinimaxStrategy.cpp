#include "MinimaxStrategy.h"

int MinimaxStrategy::minimax(Board board, char symbol, bool isMaximizing, int depth) const {
    char opponent = (symbol == 'X') ? 'O' : 'X';
    char winner = board.checkWinner();

    if (winner == symbol) {
        return 10 - depth;
    }
    if (winner == opponent) {
        return depth - 10;
    }
    if (board.isFull()) {
        return 0;
    }

    char current = isMaximizing ? symbol : opponent;
    int best = isMaximizing ? -1000 : 1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.isCellEmpty(i, j)) {
                Board temp = board;
                temp.placeMark(i, j, current);
                int score = minimax(temp, symbol, !isMaximizing, depth + 1);

                if (isMaximizing) {
                    if (score > best) {
                        best = score;
                    }
                } else {
                    if (score < best) {
                        best = score;
                    }
                }
            }
        }
    }
    return best;
}

std::pair<int, int> MinimaxStrategy::chooseMove(const Board& board, char symbol) {
    int bestScore = -1000;
    std::pair<int, int> bestMove = std::make_pair(-1, -1);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.isCellEmpty(i, j)) {
                Board temp = board;
                temp.placeMark(i, j, symbol);
                int score = minimax(temp, symbol, false, 1);

                if (score > bestScore) {
                    bestScore = score;
                    bestMove = std::make_pair(i, j);
                }
            }
        }
    }
    return bestMove;
}