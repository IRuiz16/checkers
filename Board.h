/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_BOARD_H
#define CHECKERS_BOARD_H

#include <SFML/Graphics.hpp>
#include "Piece.h"

class Board {
public:
    Board();
    ~Board();

    void initialize();
    // selectedRow/selectedCol: the clicked piece to highlight (-1 = none)
    void display(sf::RenderWindow& window, int selectedRow, int selectedCol);
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol);
    bool movePiece(int fromRow, int fromCol, int toRow, int toCol);

    Piece* getPiece(int row, int col);

    // Converts a point on the board image into a row/col. Returns false
    // if the point is outside the 8x8 squares.
    static bool pointToSquare(sf::Vector2f point, int& row, int& col);

private:
    Piece* grid[8][8];
    sf::Texture boardTexture;   // the checkers board image (board.png)
};


#endif //CHECKERS_BOARD_H
