/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_GAME_H
#define CHECKERS_GAME_H
#include "Board.h"
#include "Player.h"


class Game {
public:
    Game();
    ~Game();
    void startGame();
    void makeMove(Player player);
    bool checkWinner();

private:
    Board board;
    Player player[2];
    int currentTurn;
};


#endif //CHECKERS_GAME_H
