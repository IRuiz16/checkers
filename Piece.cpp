/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Piece.h"

Piece::Piece(int row, int col, bool isKing, Color color) {
    this->row_ = row;
    this->col_ = col;
    this->isKing_ = isKing;
    this->color_ = color;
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

Color Piece::getColor() {
    return color_;
}

int Piece::getRow() {
    return row_;
}

int Piece::getCol() {
    return col_;
}
