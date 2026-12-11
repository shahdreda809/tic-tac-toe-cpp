#include "RandomStrategy.h"
#include <vector>
#include <cstdlib>

std::pair<int, int> RandomStrategy::chooseMove(const Board& board, char symbol) {
    std::vector<std::pair<int, int>> emptyCells;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.isCellEmpty(i, j)) {
                emptyCells.push_back(std::make_pair(i, j));
            }
        }
    }

    if (emptyCells.empty()) {
        return std::make_pair(-1, -1);
    }

    int index = std::rand() % emptyCells.size();
    return emptyCells[index];
}