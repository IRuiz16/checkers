/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/
#include "Board.h"
#include <iostream>
#include <utility>

// Where the 8x8 squares sit inside board.png (the image is 1000x1000 pixels
// with a white margin and a black border around the squares).
namespace {
constexpr float boardLeft = 123.0f;
constexpr float squareSize = 94.25f;
}

void Board::initialize() {
    if (!boardTexture.loadFromFile("board.png")) {
        std::cerr << "Could not load board.png\n";
    }

    for (int r = 0; r < boardSize; r++) {
        for (int c = 0; c < boardSize; c++) {
            grid[r][c].reset();

            const bool darkSquare = (r + c) % 2 == 1;
            if (!darkSquare) {
                continue;
            }

            if (r <= 2) {
                grid[r][c] = std::make_unique<Piece>(r, c, 'W');
            } else if (r >= 5) {
                grid[r][c] = std::make_unique<Piece>(r, c, 'R');
            }
        }
    }
}

void Board::display(sf::RenderWindow& window, int selectedRow, int selectedCol) const {
    sf::Sprite boardSprite(boardTexture);
    window.draw(boardSprite);

    if (selectedRow >= 0 && selectedCol >= 0) {
        sf::RectangleShape highlight({squareSize, squareSize});
        highlight.setPosition({boardLeft + selectedCol * squareSize,
                               boardLeft + selectedRow * squareSize});
        highlight.setFillColor(sf::Color(255, 215, 0, 140));   // see-through gold
        window.draw(highlight);
    }

    const float radius = squareSize * 0.4f;
    for (int r = 0; r < boardSize; r++) {
        for (int c = 0; c < boardSize; c++) {
            const Piece* piece = grid[r][c].get();
            if (piece == nullptr) {
                continue;
            }

            sf::CircleShape circle(radius);
            circle.setOrigin({radius, radius});
            circle.setPosition({boardLeft + (piece->getCol() + 0.5f) * squareSize,
                                boardLeft + (piece->getRow() + 0.5f) * squareSize});
            circle.setOutlineThickness(3.0f);

            if (piece->getColor() == 'R') {
                circle.setFillColor(sf::Color(200, 30, 30));
                circle.setOutlineColor(sf::Color(120, 0, 0));
            } else {
                circle.setFillColor(sf::Color(245, 245, 245));
                circle.setOutlineColor(sf::Color(150, 150, 150));
            }

            // Selected piece gets a thick gold ring
            if (r == selectedRow && c == selectedCol) {
                circle.setOutlineThickness(7.0f);
                circle.setOutlineColor(sf::Color(255, 200, 0));
            }
            window.draw(circle);
        }
    }
}

bool Board::isValidMove(int fromRow, int fromCol, int toRow, int toCol) const {
    return isValidSpaceToMove(fromRow, fromCol, toRow, toCol);
}

bool Board::movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    if (!isValidMove(fromRow, fromCol, toRow, toCol)) {
        return false;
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

bool Board::pointToSquare(sf::Vector2f point, int& row, int& col) {
    const float x = point.x - boardLeft;
    const float y = point.y - boardLeft;
    if (x < 0 || y < 0 || x >= boardSize * squareSize || y >= boardSize * squareSize) {
        return false;
    }
    col = static_cast<int>(x / squareSize);
    row = static_cast<int>(y / squareSize);
    return true;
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
