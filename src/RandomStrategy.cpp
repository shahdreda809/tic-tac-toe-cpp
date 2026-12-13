#include "RandomStrategy.h"
#include <vector>
#include <cstdlib>

std::pair<int, int> RandomStrategy::chooseMove(const Board& board, char symbol) {
    // Collect every empty cell on the board.
    std::vector<std::pair<int, int>> emptyCells;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.isCellEmpty(i, j)) {
                emptyCells.push_back(std::make_pair(i, j));
            }
        }
    }

    // Safety check: with a full board there is nothing to choose, and the
    // modulo below would divide by zero.
    if (emptyCells.empty()) {
        return std::make_pair(-1, -1);
    }

    // Pick one of the empty cells at random.
    int index = std::rand() % emptyCells.size();
    return emptyCells[index];
}
