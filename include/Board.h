#ifndef BOARD_H
#define BOARD_H

// Board: the 3x3 Tic-Tac-Toe grid.
// The grid is private and can only be changed through validated methods
// (encapsulation). An empty cell is stored as a space character (' ').
class Board {
private:
    char grid[3][3];

public:
    // Creates an empty board.
    Board();

    // Places a mark at (row, col).
    // Returns false if the position is out of range or already taken.
    bool placeMark(int row, int col, char symbol);

    // Returns true if (row, col) is inside the board and has no mark.
    bool isCellEmpty(int row, int col) const;

    // Returns 'X' or 'O' if that symbol has three in a row,
    // or a space (' ') if there is no winner yet.
    char checkWinner() const;

    // Returns true when no empty cell is left.
    bool isFull() const;

    // Clears every cell so a new round can start.
    void reset();

    // Prints the board to the console.
    void display() const;
};

#endif
