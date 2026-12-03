/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_PIECE_H
#define CHECKERS_PIECE_H

class Piece {
public:
    Piece(int row, int col, char color, bool king = false);

    char getColor() const;
    int getRow() const;
    int getCol() const;
    void setPosition(int row, int col);

    void promote();
    bool isKing() const;

private:
    int row;
    int col;
    char color;   // 'R' = Red player's piece, 'W' = White player's piece
    bool king;

    const int seven = 7;
    const int zero = 0;
};

#endif //CHECKERS_PIECE_H
