//
// Created by ruizi on 11/1/2026.
//

#ifndef CHECKERS_PIECE_H
#define CHECKERS_PIECE_H


class Piece {
public:
    bool isKing();
    void promote();
    char getColor();

private:
    int row;
    int col;
    char color;
    bool king;
};


#endif //CHECKERS_PIECE_H
