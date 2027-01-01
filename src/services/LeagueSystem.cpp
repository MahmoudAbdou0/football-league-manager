#include "LeagueSystem.h"

#include <stdexcept>

#include "../models/Date.h"
#include "../models/League.h"

LeagueSystem::LeagueSystem() {
    users.push_back(
        new User("admin", "League Organizer", Role::ORGANIZER, UserStatus::APPROVED));
}

LeagueSystem::~LeagueSystem() {
    delete league;
    for (User* user : users) {
        delete user;
    }
}

void LeagueSystem::signUp(const std::string& id, const std::string& name, Role role) {
    // TODO
    throw std::logic_error("LeagueSystem::signUp() is not written yet");
}

void LeagueSystem::approveUser(const std::string& id) {
    // TODO
    throw std::logic_error("LeagueSystem::approveUser() is not written yet");
}

void LeagueSystem::rejectUser(const std::string& id) {
    // TODO
    throw std::logic_error("LeagueSystem::rejectUser() is not written yet");
}

std::vector<User*> LeagueSystem::getPendingUsers() const {
    // TODO
    throw std::logic_error("LeagueSystem::getPendingUsers() is not written yet");
}

User* LeagueSystem::login(const std::string& id) {
    // TODO
    throw std::logic_error("LeagueSystem::login() is not written yet");
}

void LeagueSystem::createLeague(const std::string& name, const Date& startDate) {
    // TODO
    throw std::logic_error("LeagueSystem::createLeague() is not written yet");
}

League* LeagueSystem::getLeague() const {
    return league;
}

User* LeagueSystem::findUser(const std::string& id) const {
    // TODO
    throw std::logic_error("LeagueSystem::findUser() is not written yet");
}
