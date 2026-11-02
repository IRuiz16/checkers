//
// Created by ruizi on 11/1/2026.
//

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
