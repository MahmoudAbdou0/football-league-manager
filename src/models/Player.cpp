#include "Player.h"

Player::Player(const std::string& id, const std::string& name, int shirtNumber,
               const std::string& position)
    : id(id), name(name), shirtNumber(shirtNumber), position(position) {
    // TODO: reject empty values.
}

std::string Player::getId() const {
    return id;
}

std::string Player::getName() const {
    return name;
}

int Player::getShirtNumber() const {
    return shirtNumber;
}

std::string Player::getPosition() const {
    return position;
}
