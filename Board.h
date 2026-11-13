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
    bool isValidMove(Piece &piece, int newRow, int newCol);
    bool movePiece(Color color, int row, int col);

private:
    static const int BOARD_SIZE = 8;
    Piece* grid[BOARD_SIZE][BOARD_SIZE];
};


#endif //CHECKERS_BOARD_H
