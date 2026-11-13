/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/
#include "Board.h"
#include "Piece.h"

void Board::initialize() {
}

void Board::display() {
}

bool Board::isValidMove(Piece &piece, int newRow, int newCol) {
    int row = piece.getRow(); // -->
    int col = piece.getCol(); // |
    // will need to validate move but will need to knwo which piece it is
    // piece will determine what move is valid
    if (piece.getColor() == WHITE) {
        
    }
}

bool Board::movePiece(Color color, int row, int col) {
}
