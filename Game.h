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
    void startGame();
    void makeMove(int row, int col);   // called when a square is clicked
    bool checkWinner();

private:
    Board board;
    Player player[2];
    int currentTurn;
    int selectedRow;   // square of the highlighted piece, -1 if none
    int selectedCol;
};


#endif //CHECKERS_GAME_H