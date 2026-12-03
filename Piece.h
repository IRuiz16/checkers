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

    char getColor() const;
    int getRow() const;
    int getCol() const;
    void setPosition(int row, int col);
    bool isKing();

private:
    int row;
    int col;
    char color;   // 'R' = Red player's piece, 'W' = White player's piece
};

#endif //CHECKERS_PIECE_H
