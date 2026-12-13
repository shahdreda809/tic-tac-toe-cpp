#include "MinimaxStrategy.h"

int MinimaxStrategy::minimax(Board board, char symbol, bool isMaximizing, int depth) const {
    char opponent = (symbol == 'X') ? 'O' : 'X';
    char winner = board.checkWinner();

    // Base cases: the game is over, so return its score.
    // Subtracting depth makes quick wins score higher than slow wins,
    // and slow losses score higher than quick losses.
    if (winner == symbol) {
        return 10 - depth;
    }
    if (winner == opponent) {
        return depth - 10;
    }
    if (board.isFull()) {
        return 0;
    }

    // The maximizing player wants the highest score, the minimizing one the lowest,
    // so each starts from the worst possible value.
    char current = isMaximizing ? symbol : opponent;
    int best = isMaximizing ? -1000 : 1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.isCellEmpty(i, j)) {
                // Try the move on a copy, then ask what happens next
                // with the other player to move (recursion).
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

    // Score every empty cell and keep the one with the highest score.
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.isCellEmpty(i, j)) {
                Board temp = board;
                temp.placeMark(i, j, symbol);

                // After our move it is the opponent's turn (isMaximizing = false),
                // and one move has been played (depth = 1).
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
