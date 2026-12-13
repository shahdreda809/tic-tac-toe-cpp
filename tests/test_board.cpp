#include "Board.h"
#include "TestUtils.h"

int main() {
    for (int r = 0; r < 3; r++) {
        Board board;
        for (int c = 0; c < 3; c++) {
            board.placeMark(r, c, 'X');
        }
        check("Row " + std::to_string(r) + " win", board.checkWinner() == 'X');
    }

    for (int c = 0; c < 3; c++) {
        Board board;
        for (int r = 0; r < 3; r++) {
            board.placeMark(r, c, 'O');
        }
        check("Column " + std::to_string(c) + " win", board.checkWinner() == 'O');
    }

    Board mainDiagonal;
    mainDiagonal.placeMark(0, 0, 'X');
    mainDiagonal.placeMark(1, 1, 'X');
    mainDiagonal.placeMark(2, 2, 'X');
    check("Main diagonal win", mainDiagonal.checkWinner() == 'X');

    Board antiDiagonal;
    antiDiagonal.placeMark(0, 2, 'O');
    antiDiagonal.placeMark(1, 1, 'O');
    antiDiagonal.placeMark(2, 0, 'O');
    check("Anti diagonal win", antiDiagonal.checkWinner() == 'O');

    Board draw;
    draw.placeMark(0, 0, 'X');
    draw.placeMark(0, 1, 'O');
    draw.placeMark(0, 2, 'X');
    draw.placeMark(1, 0, 'X');
    draw.placeMark(1, 1, 'O');
    draw.placeMark(1, 2, 'O');
    draw.placeMark(2, 0, 'O');
    draw.placeMark(2, 1, 'X');
    draw.placeMark(2, 2, 'X');
    check("Draw: board is full", draw.isFull());
    check("Draw: no winner", draw.checkWinner() == ' ');

    Board empty;
    check("Empty board: no winner", empty.checkWinner() == ' ');
    check("Empty board: not full", !empty.isFull());

    Board twoInRow;
    twoInRow.placeMark(0, 0, 'X');
    twoInRow.placeMark(0, 1, 'X');
    check("Two in a row is not a win", twoInRow.checkWinner() == ' ');

    Board mixed;
    mixed.placeMark(0, 0, 'X');
    mixed.placeMark(0, 1, 'O');
    mixed.placeMark(0, 2, 'X');
    check("Mixed row is not a win", mixed.checkWinner() == ' ');

    Board taken;
    taken.placeMark(1, 1, 'X');
    check("Place on taken cell is rejected", !taken.placeMark(1, 1, 'O'));
    check("Taken cell keeps original mark", !taken.isCellEmpty(1, 1));

    Board range;
    check("Row out of range is rejected", !range.placeMark(3, 0, 'X'));
    check("Negative column is rejected", !range.placeMark(0, -1, 'X'));

    Board resetBoard;
    resetBoard.placeMark(0, 0, 'X');
    resetBoard.placeMark(1, 1, 'O');
    resetBoard.reset();
    check("Reset empties every cell", resetBoard.isCellEmpty(0, 0) && resetBoard.isCellEmpty(1, 1));

    return summary();
}