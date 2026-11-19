/**
* Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Player.h"

Player::Player() : name(""), color(' ') {
}

Player::Player(const std::string& name, char color) : name(name), color(color) {
}

std::string Player::getName() {
    return name;
}

char Player::getColor() {
    return color;
}

bool Player::hasMoves() {
}

bool Player::owns(Piece* piece) {
    return piece != nullptr && piece->getColor() == color;
}
