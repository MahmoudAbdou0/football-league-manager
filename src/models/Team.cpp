#include "Team.h"

#include <stdexcept>

#include "Player.h"

Team::Team(const std::string& name, User* manager) : name(name), manager(manager) {}

Team::~Team() {
    for (Player* player : players) {
        delete player;
    }
}

void Team::addPlayer(Player* player) {
    // TODO
    throw std::logic_error("Team::addPlayer() is not written yet");
}

void Team::removePlayer(const std::string& playerId) {
    // TODO
    throw std::logic_error("Team::removePlayer() is not written yet");
}

std::vector<Player*> Team::getPlayers() const {
    return players;
}

std::string Team::getName() const {
    return name;
}

User* Team::getManager() const {
    return manager;
}
