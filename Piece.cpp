/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Piece.h"

Piece::Piece(int row, int col, bool isKing) {
    this->row_ = row;
    this->col_ = col;
    this->isKing_ = isKing;
}

bool Piece::isKing() {
    return isKing_;
}

void Piece::promote() {
    if (!isKing_) {
        isKing_ = true;
        //update the physical piece to represent the king on the board here?
    }
}

char Piece::getColor() {
    return color_;
}

int Piece::getRow() {
    return row_;
}

int Piece::getCol() {
    return col_;
}
