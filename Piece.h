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
    Piece(int row, int col, bool isKing);
    bool isKing();
    void promote();
    char getColor();
    int getRow();
    int getCol();

private:
    int row_;
    int col_;
    char color_;
    bool isKing_;
};


#endif //CHECKERS_PIECE_H
