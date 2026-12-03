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
    void startGame();
    void makeMove(int row, int col);
    Player players[2] = {
        Player("Red", 'R'),
        Player("White", 'W')
    };

private:
    friend class GameTests;

    Board board;
    int selectedRow = -1;   // -1 when no piece is selected
    int selectedCol = -1;
    int currentTurn = 0;
    bool mustContinueJump = false;
};

#endif //CHECKERS_GAME_H
