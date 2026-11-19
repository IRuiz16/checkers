/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Piece.h"

Piece::Piece(int row, int col, char color)
    : row(row), col(col), color(color), king(false) {
}

bool Piece::isKing() {
}

void Piece::promote() {
}

char Piece::getColor() {
    return color;
}

int Piece::getRow() {
    return row;
}

int Piece::getCol() {
    return col;
}

void Piece::setPosition(int newRow, int newCol) {
    row = newRow;
    col = newCol;
}