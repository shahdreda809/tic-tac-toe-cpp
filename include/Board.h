#ifndef BOARD_H
#define BOARD_H

class Board {
private:
    char grid[3][3];

public:
    Board();
    bool placeMark(int row, int col, char symbol);
    bool isCellEmpty(int row, int col) const;
    char checkWinner() const;
    bool isFull() const;
    void reset();
    void display() const;
};

#endif