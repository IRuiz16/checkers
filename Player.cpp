/**
 * Final Project: Checkers
 * CSC 2210-002
 * Isabella Ruiz
 * Sahej Kaur
 **/

#include "Player.h"

Player::Player() = default;

Player::Player(const std::string& name, char color) : name(name), color(color) {
}

const std::string& Player::getName() const {
    return name;
}

char Player::getColor() const {
    return color;
}

bool Player::owns(const Piece* piece) const {
    return piece != nullptr && piece->getColor() == color;
}
