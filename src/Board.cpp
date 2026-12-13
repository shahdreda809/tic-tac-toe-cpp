#include "Board.h"
#include <iostream>

Board::Board() {
    reset();
}

bool Board::isCellEmpty(int row, int col) const {
    // Reject positions outside the 3x3 grid so we never read out of bounds.
    if (row < 0 || row > 2 || col < 0 || col > 2) {
        return false;
    }
    return grid[row][col] == ' ';
}

bool Board::placeMark(int row, int col, char symbol) {
    if (!isCellEmpty(row, col)) {
        return false;
    }
    grid[row][col] = symbol;
    return true;
}

char Board::checkWinner() const {
    for (int i = 0; i < 3; i++) {
        // Row i: all three cells match and are not empty.
        if (grid[i][0] != ' ' && grid[i][0] == grid[i][1] && grid[i][1] == grid[i][2]) {
            return grid[i][0];
        }
        // Column i: all three cells match and are not empty.
        if (grid[0][i] != ' ' && grid[0][i] == grid[1][i] && grid[1][i] == grid[2][i]) {
            return grid[0][i];
        }
    }

    // Both diagonals pass through the center cell, so check it once.
    if (grid[1][1] != ' ') {
        if (grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2]) {
            return grid[1][1];
        }
        if (grid[0][2] == grid[1][1] && grid[1][1] == grid[2][0]) {
            return grid[1][1];
        }
    }
    return ' ';
}

bool Board::isFull() const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i][j] == ' ') {
                return false;
            }
        }
    }
    return true;
}

void Board::reset() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            grid[i][j] = ' ';
        }
    }
}

void Board::display() const {
    for (int i = 0; i < 3; i++) {
        std::cout << " " << grid[i][0] << " | " << grid[i][1] << " | " << grid[i][2] << "\n";
        if (i < 2) {
            std::cout << "---+---+---\n";
        }
    }
}
