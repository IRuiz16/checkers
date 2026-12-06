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

    const bool validJump = isValidJump(fromRow, fromCol, toRow, toCol);

    return validJump ||
           (std::abs(toRow - fromRow) == 1 &&
            !mustTakePiece(getPiece(fromRow, fromCol)->getColor()));
}

bool Board::canSelectPiece(int row, int col, char color) const {
    const Piece* piece = getPiece(row, col);

    if (piece == nullptr || piece->getColor() != color) {
        return false;
    }

    bool canSelect = false;

    if (mustTakePiece(color)) {
        canSelect = hasJump(row, col);
    } else {
        for (int rowOffset : {-1, 1}) {
            for (int colOffset : {-1, 1}) {
                if (isValidMove(row, col, row + rowOffset, col + colOffset)) {
                    canSelect = true;
                }
            }
        }
    }
    return canSelect;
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

bool Board::hasMoves(char color) const {
    for (int row = 0; row < boardSize; ++row) {
        for (int col = 0; col < boardSize; ++col) {
            const Piece* piece = getPiece(row, col);
            if (piece == nullptr || piece->getColor() != color) {
                continue;
            }

            for (int rowOffset : {-1, 1}) {
                for (int colOffset : {-1, 1}) {
                    if (isValidMove(row, col, row + rowOffset, col + colOffset)) {
                        return true;
                    }
                }
            }
            if (hasJump(row, col)) {
                return true;
            }
        }
    }
    return false;
}

bool Board::movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    if (!isValidMove(fromRow, fromCol, toRow, toCol)) {
        return false;
    }

    if (isValidJump(fromRow, fromCol, toRow, toCol)) {
        grid[(fromRow + toRow) / 2][(fromCol + toCol) / 2].reset();
    }

    grid[toRow][toCol] = std::move(grid[fromRow][fromCol]);
    Piece* piece = grid[toRow][toCol].get();
    piece->setPosition(toRow, toCol);

    if (!piece->isKing() && ((piece->getColor() == 'R' && toRow == 0) ||
        (piece->getColor() == 'W' && toRow == 7))) {
        piece->promote();
    }
    return true;
}

const Piece* Board::getPiece(int row, int col) const {
    if (row < 0 || row >= boardSize || col < 0 || col >= boardSize) {
        return nullptr;
    }
    return grid[row][col].get();
}

Board::PieceStats Board::getPieceStats(char color) const {
    PieceStats stats;
    int remaining = 0;
    for (const auto& row : grid) {
        for (const auto& piece : row) {
            if (piece != nullptr && piece->getColor() == color) {
                ++remaining;
                if (piece->isKing()) {
                    ++stats.kings;
                }
            }
        }
    }
    stats.captured = startingPiecesPerPlayer - remaining;
    return stats;
}

bool Board::isValidSpaceToMove(int fromRow, int fromCol,
                               int toRow, int toCol) const {
    const bool validStart = fromRow >= 0 && fromRow < boardSize &&
                            fromCol >= 0 && fromCol < boardSize;

    const bool validEnd = toRow >= 0 && toRow < boardSize &&
                          toCol >= 0 && toCol < boardSize;

    if (!validStart || !validEnd || !grid[fromRow][fromCol]) {
        return false;
    }

    const Piece* piece = grid[fromRow][fromCol].get();

    const bool validDirection = piece->isKing() ||
                               (piece->getColor() == 'R' && toRow <= fromRow) ||
                               (piece->getColor() == 'W' && toRow >= fromRow);

    const bool emptyDestination = grid[toRow][toCol] == nullptr;
    const bool darkSquare = (toRow + toCol) % 2 != 0;

    return validDirection && emptyDestination && darkSquare;
}

bool Board::mustTakePiece(char color) const {
    for (int row = 0; row < boardSize; ++row) {
        for (int col = 0; col < boardSize; ++col) {
            const Piece* currPiece = getPiece(row, col);
            if (currPiece != nullptr && currPiece->getColor() == color && hasJump(row, col)) {
                return true;
            }
        }
    }
    return false;
}
