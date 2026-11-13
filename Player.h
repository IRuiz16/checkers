/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_PLAYER_H
#define CHECKERS_PLAYER_H
#include <string>
#include "Piece.h"


class Player {
public:
    Player();
    Player(const std::string& name, char color);

    std::string getName();
    char getColor();
    bool hasMoves();
    bool owns(Piece* piece);   // a piece belongs to the player with the same color

private:
    std::string name;
    char color;
};


#endif //CHECKERS_PLAYER_H
