/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#ifndef CHECKERS_PLAYER_H
#define CHECKERS_PLAYER_H
#include <string>
#include "Color.h"


class Player {
public:
    std::string getName();
    Color getColor();
    bool hasMoves();

private:
    std::string name;
    Color color = WHITE;
};


#endif //CHECKERS_PLAYER_H
