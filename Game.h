/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_GAME_H
#define CHECKERS_GAME_H
#include "Board.h"

class Game {
public:
    void startGame();
    void makeMove(int row, int col);   // called when a square is clicked

private:
    Board board;
    int selectedRow = -1;   // -1 when no piece is selected
    int selectedCol = -1;
};

#endif //CHECKERS_GAME_H
