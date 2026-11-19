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
    Piece(int row, int col, char color);

    bool isKing();
    void promote();
    char getColor();
    int getRow();
    int getCol();
    void setPosition(int row, int col);

private:
    int row;
    int col;
    char color;   // 'R' = Red player's piece, 'W' = White player's piece
    bool king;
};


#endif //CHECKERS_PIECE_H