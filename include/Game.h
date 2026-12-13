#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"

// Game: runs rounds, alternates turns, and keeps the score.
// A Game owns its Board (composition) but only uses its two players
// (association), so it never deletes them. It works with Player pointers
// only, so it does not care whether a player is human or computer.
class Game {
private:
    Board board;
    Player* player1;
    Player* player2;
    Player* currentPlayer;
    int score1;
    int score2;
    int draws;

    // Gives the turn to the other player.
    void switchTurn();

public:
    // player1 always moves first in every round.
    Game(Player* player1, Player* player2);

    // Plays rounds until the user chooses to quit.
    void play();

    // Plays one complete round and updates the score.
    void playRound();

    void showScore() const;
    void resetScore();
};

#endif
