//
// Created by ruizi on 11/1/2026.
//

#ifndef CHECKERS_GAME_H
#define CHECKERS_GAME_H
#include "Board.h"
#include "Player.h"


class Game {
public:
    void startGame();
    void makeMove();
    bool checkWinner();

private:
    Board board;
    Player player[2];
    int currentTurn;
};


#endif //CHECKERS_GAME_H
