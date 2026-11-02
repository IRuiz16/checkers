/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_BOARD_H
#define CHECKERS_BOARD_H

#include "Piece.h"

class Board {
public:
    void initialize();
    void display();
    bool isValidMove();
    bool movePiece();

private:
    Piece* grid[8][8];
};


#endif //CHECKERS_BOARD_H
