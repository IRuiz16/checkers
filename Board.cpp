/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/
#include "Board.h"
#include <cstdlib>
#include <utility>

void Board::initialize() {
    loadBoardTexture();
    initializePieces();
}

void Board::initializePieces() {
    for (int r = 0; r < boardSize; r++) {
        for (int c = 0; c < boardSize; c++) {
            grid[r][c].reset();

            if (isDarkSquare(r, c)) {
                if (r <= 2) {
                    grid[r][c] = std::make_unique<Piece>(r, c, 'W');
                } else if (r >= 5) {
                    grid[r][c] = std::make_unique<Piece>(r, c, 'R');
                }
            }
        }
    }
}

bool Board::isDarkSquare(int row, int col) const {
    return (row + col) % 2 == 1;
}

bool Board::isValidMove(int fromRow, int fromCol, int toRow, int toCol) const {
    if (!isValidSpaceToMove(fromRow, fromCol, toRow, toCol) ||
        !isDiagonal(fromRow, fromCol, toRow, toCol)) {
        return false;
    }

    return std::abs(toRow - fromRow) == 1 ||
           isValidJump(fromRow, fromCol, toRow, toCol);
}

bool Board::isValidJump(int fromRow, int fromCol, int toRow, int toCol) const {
    if (!isValidSpaceToMove(fromRow, fromCol, toRow, toCol) ||
        !isDiagonal(fromRow, fromCol, toRow, toCol) ||
        std::abs(toRow - fromRow) != 2) {
        return false;
    }

    const Piece* jumped = getPiece((fromRow + toRow) / 2, (fromCol + toCol) / 2);
    return jumped != nullptr && jumped->getColor() != grid[fromRow][fromCol]->getColor();
}

bool Board::hasJump(int row, int col) const {
    if (getPiece(row, col) == nullptr) {
        return false;
    }

    for (int rowOffset : {-2, 2}) {
        for (int colOffset : {-2, 2}) {
            if (isValidJump(row, col, row + rowOffset, col + colOffset)) {
                return true;
            }
        }
    }
    return false;
}

bool Board::isDiagonal(int fromRow, int fromCol, int toRow, int toCol) {
    const int rowDistance = std::abs(toRow - fromRow);
    const int colDistance = std::abs(toCol - fromCol);
    return rowDistance > 0 && rowDistance == colDistance;
}

bool Board::movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    if (!isValidMove(fromRow, fromCol, toRow, toCol)) {
        return false;
    }

    if (isValidJump(fromRow, fromCol, toRow, toCol)) {
        grid[(fromRow + toRow) / 2][(fromCol + toCol) / 2].reset();
    }

    grid[toRow][toCol] = std::move(grid[fromRow][fromCol]);
    grid[toRow][toCol]->setPosition(toRow, toCol);
    return true;
}

const Piece* Board::getPiece(int row, int col) const {
    if (row < 0 || row >= boardSize || col < 0 || col >= boardSize) {
        return nullptr;
    }
    return grid[row][col].get();
}

bool Board::isValidSpaceToMove(int fromRow, int fromCol, int toRow, int toCol) const {
    const bool validStart = fromRow >= 0 && fromRow < boardSize &&
                            fromCol >= 0 && fromCol < boardSize;

    const bool validEnd = toRow >= 0 && toRow < boardSize &&
                          toCol >= 0 && toCol < boardSize;

    if (!validStart || !validEnd) {
        return false;
    }

    const bool hasPiece = grid[fromRow][fromCol] != nullptr;
    const bool emptyDestination = grid[toRow][toCol] == nullptr;
    const bool darkSquare = (toRow + toCol) % 2 != 0;

    return hasPiece && emptyDestination && darkSquare;
}
