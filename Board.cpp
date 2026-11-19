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
void Board::display(sf::RenderWindow& window, int selectedRow, int selectedCol) {
    sf::Sprite boardSprite(boardTexture);
    window.draw(boardSprite);

    // Highlight the square of the selected piece
    if (selectedRow >= 0 && selectedCol >= 0) {
        sf::RectangleShape highlight({SQUARE_SIZE, SQUARE_SIZE});
        highlight.setPosition({BOARD_LEFT + selectedCol * SQUARE_SIZE,
                               BOARD_LEFT + selectedRow * SQUARE_SIZE});
        highlight.setFillColor(sf::Color(255, 215, 0, 140));   // see-through gold
        window.draw(highlight);
    }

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

            // Selected piece gets a thick gold ring
            if (r == selectedRow && c == selectedCol) {
                circle.setOutlineThickness(7.0f);
                circle.setOutlineColor(sf::Color(255, 200, 0));
            }
            window.draw(circle);
        }
    }
}

// For now a move is valid if there is a piece on the starting square and
// the destination is an empty dark square.
bool Board::isValidMove(int fromRow, int fromCol, int toRow, int toCol) {
    if (fromRow < 0 || fromRow > 7 || fromCol < 0 || fromCol > 7) return false;
    if (toRow < 0 || toRow > 7 || toCol < 0 || toCol > 7) return false;
    if (grid[fromRow][fromCol] == nullptr) return false;
    if (grid[toRow][toCol] != nullptr) return false;
    if ((toRow + toCol) % 2 == 0) return false;   // pieces stay on dark squares
    return true;
}

bool Board::movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    if (!isValidMove(fromRow, fromCol, toRow, toCol)) return false;

    grid[toRow][toCol] = grid[fromRow][fromCol];
    grid[fromRow][fromCol] = nullptr;
    grid[toRow][toCol]->setPosition(toRow, toCol);
    return true;
}

Piece* Board::getPiece(int row, int col) {
    if (row < 0 || row > 7 || col < 0 || col > 7) return nullptr;
    return grid[row][col];
}

bool Board::pointToSquare(sf::Vector2f point, int& row, int& col) {
    float x = point.x - BOARD_LEFT;
    float y = point.y - BOARD_LEFT;
    if (x < 0 || y < 0 || x >= 8 * SQUARE_SIZE || y >= 8 * SQUARE_SIZE) return false;
    col = static_cast<int>(x / SQUARE_SIZE);
    row = static_cast<int>(y / SQUARE_SIZE);
    return true;
}