/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/
#include "Board.h"
#include <iostream>

namespace {
constexpr float boardLeft = 123.0f;
constexpr float squareSize = 94.25f;
}

void Board::loadBoardTexture() {
    if (!boardTexture.loadFromFile("board.png")) {
        std::cerr << "Could not load board.png\n";
    }
}

// Board rendering

void Board::display(sf::RenderWindow& window, int selectedRow, int selectedCol) const {
    drawBoard(window);
    drawHighlight(window, selectedRow, selectedCol);
    drawPieces(window, selectedRow, selectedCol);
}

void Board::drawBoard(sf::RenderWindow& window) const {
    sf::Sprite boardSprite(boardTexture);
    window.draw(boardSprite);
}

void Board::drawHighlight(sf::RenderWindow& window, int selectedRow, int selectedCol) const {
    if (selectedRow >= 0 && selectedCol >= 0) {
        sf::RectangleShape highlight({squareSize, squareSize});

        highlight.setPosition({
            boardLeft + selectedCol * squareSize,
            boardLeft + selectedRow * squareSize
        });

        highlight.setFillColor(sf::Color(255, 215, 0, 140));
        window.draw(highlight);
    }
}

void Board::drawPieces(sf::RenderWindow& window, int selectedRow, int selectedCol) const {
    for (int r = 0; r < boardSize; r++) {
        for (int c = 0; c < boardSize; c++) {
            const Piece* piece = grid[r][c].get();

            if (piece != nullptr) {
                bool isSelected = (r == selectedRow && c == selectedCol);
                drawPiece(window, piece, isSelected);
            }
        }
    }
}

void Board::drawPiece(sf::RenderWindow& window, const Piece* piece, bool isSelected) const {
    const float radius = squareSize * 0.4f;

    sf::CircleShape circle(radius);
    circle.setOrigin({radius, radius});

    circle.setPosition({
        boardLeft + (piece->getCol() + 0.5f) * squareSize,
        boardLeft + (piece->getRow() + 0.5f) * squareSize
    });

    setPieceAppearance(circle, piece->getColor(), isSelected);

    window.draw(circle);
}

void Board::setPieceAppearance(sf::CircleShape& circle, char color, bool isSelected) const {
    circle.setOutlineThickness(3.0f);

    // Set the piece's color
    if (color == 'R') {
        circle.setFillColor(sf::Color(200, 30, 30));
        circle.setOutlineColor(sf::Color(120, 0, 0));
    } else {
        circle.setFillColor(sf::Color(245, 245, 245));
        circle.setOutlineColor(sf::Color(150, 150, 150));
    }

    // Selected piece gets a thick gold ring
    if (isSelected) {
        circle.setOutlineThickness(7.0f);
        circle.setOutlineColor(sf::Color(255, 200, 0));
    }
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
