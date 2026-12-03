/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_BOARD_H
#define CHECKERS_BOARD_H

#include <SFML/Graphics.hpp>
#include <memory>
#include "Piece.h"

class Board {
public:
    void initialize();
    // selectedRow/selectedCol: the clicked piece to highlight (-1 = none)
    void display(sf::RenderWindow& window, int selectedRow, int selectedCol) const;
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool movePiece(int fromRow, int fromCol, int toRow, int toCol);

    const Piece* getPiece(int row, int col) const;

    // Converts a point on the board image into a row/col. Returns false
    // if the point is outside the 8x8 squares.
    static bool pointToSquare(sf::Vector2f point, int& row, int& col);

private:
    static constexpr int boardSize = 8;
    std::unique_ptr<Piece> grid[boardSize][boardSize];
    sf::Texture boardTexture;

    bool isValidSpaceToMove(int fromRow, int fromCol, int toRow, int toCol) const;
};

#endif //CHECKERS_BOARD_H
