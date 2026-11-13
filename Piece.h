/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_PIECE_H
#define CHECKERS_PIECE_H

#include "Color.h"


class Piece {
public:
    Piece(int row, int col, bool isKing, Color color);
    bool isKing();
    void promote();
    Color getColor();
    int getRow();
    int getCol();

private:
    int row_;
    int col_;
    Color color_;
    bool isKing_;
};


#endif //CHECKERS_PIECE_H
