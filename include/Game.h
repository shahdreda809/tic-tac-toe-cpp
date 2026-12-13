#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"

class Game {
private:
    Board board;
    Player* player1;
    Player* player2;
    Player* currentPlayer;
    int score1;
    int score2;
    int draws;

    void switchTurn();

public:
    Game(Player* player1, Player* player2);
    void play();
    void playRound();
    void showScore() const;
    void resetScore();
};

#endif