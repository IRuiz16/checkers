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
    void display(sf::RenderWindow& window);
    bool isValidMove();
    bool movePiece();

private:
    Piece* grid[8][8];
    sf::Texture boardTexture;   // the checkers board image (board.png)
};


#endif //CHECKERS_BOARD_H
