/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Piece.h"

Piece::Piece(int row, int col, char color, bool king)
    : row(row), col(col), color(color), king(king) {
}

char Piece::getColor() const {
    return color;
}

int Piece::getRow() const {
    return row;
}

int Piece::getCol() const {
    return col;
}

void Piece::setPosition(int newRow, int newCol) {
    row = newRow;
    col = newCol;
}

void Piece::promote() {
    king = true;
}

bool Piece:: isKing() const {
    return king;
}
