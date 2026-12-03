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

    const std::string& getName() const;
    char getColor() const;
    bool owns(const Piece* piece) const;

private:
    std::string name;
    char color = ' ';
};

#endif //CHECKERS_PLAYER_H
