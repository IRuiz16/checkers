/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/
#include "Board.h"
#include <iostream>

// Where the 8x8 squares sit inside board.png (the image is 1000x1000 pixels
// with a white margin and a black border around the squares).
const float BOARD_LEFT  = 123.0f;
const float SQUARE_SIZE = 94.25f;

Board::Board() {
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            grid[r][c] = nullptr;
}

Board::~Board() {
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            delete grid[r][c];
}

// Loads the board image and puts the 12 pieces of each player on the
// dark squares of their first three rows.
void Board::initialize() {
    if (!boardTexture.loadFromFile("board.png")) {
        std::cerr << "Could not load board.png\n";
    }

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            delete grid[r][c];
            grid[r][c] = nullptr;

            bool darkSquare = (r + c) % 2 == 1;
            if (!darkSquare) continue;

            if (r <= 2)      grid[r][c] = new Piece(r, c, 'W');   // White player, top
            else if (r >= 5) grid[r][c] = new Piece(r, c, 'R');   // Red player, bottom
        }
    }
}

// Draws the board image, then each piece on top of its square.
void Board::display(sf::RenderWindow& window) {
    sf::Sprite boardSprite(boardTexture);
    window.draw(boardSprite);

    float radius = SQUARE_SIZE * 0.4f;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece* p = grid[r][c];
            if (p == nullptr) continue;

            sf::CircleShape circle(radius);
            circle.setOrigin({radius, radius});
            circle.setPosition({BOARD_LEFT + (p->getCol() + 0.5f) * SQUARE_SIZE,
                                BOARD_LEFT + (p->getRow() + 0.5f) * SQUARE_SIZE});
            circle.setOutlineThickness(3.0f);

            if (p->getColor() == 'R') {
                circle.setFillColor(sf::Color(200, 30, 30));
                circle.setOutlineColor(sf::Color(120, 0, 0));
            } else {
                circle.setFillColor(sf::Color(245, 245, 245));
                circle.setOutlineColor(sf::Color(150, 150, 150));
            }
            window.draw(circle);
        }
    }
}

bool Board::isValidMove() {
}

bool Board::movePiece() {
}
