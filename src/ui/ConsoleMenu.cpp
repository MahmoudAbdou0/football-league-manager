#include "ConsoleMenu.h"

#include <iostream>
#include <stdexcept>

#include "../models/League.h"
#include "../models/Match.h"
#include "../models/Player.h"
#include "../models/Referee.h"
#include "../models/Team.h"
#include "../models/User.h"
#include "../models/Venue.h"
#include "../services/LeagueSystem.h"

ConsoleMenu::ConsoleMenu(LeagueSystem* system) : system(system) {}

void ConsoleMenu::run() {
    // TODO: replace this line with the menu loop.
    std::cout << "Football League Manager: the menus are not written yet.\n";
}

void ConsoleMenu::showMainMenu() {
    // TODO
    throw std::logic_error("ConsoleMenu::showMainMenu() is not written yet");
}

void ConsoleMenu::showOrganizerMenu() {
    // TODO
    throw std::logic_error("ConsoleMenu::showOrganizerMenu() is not written yet");
}

void ConsoleMenu::showTeamManagerMenu() {
    // TODO
    throw std::logic_error("ConsoleMenu::showTeamManagerMenu() is not written yet");
}

void ConsoleMenu::showRefereeMenu() {
    // TODO
    throw std::logic_error("ConsoleMenu::showRefereeMenu() is not written yet");
}

int ConsoleMenu::readNumber(int min, int max) {
    // TODO
    throw std::logic_error("ConsoleMenu::readNumber() is not written yet");
}

std::string ConsoleMenu::readText() {
    // TODO
    throw std::logic_error("ConsoleMenu::readText() is not written yet");
}

Date ConsoleMenu::readDate() {
    // TODO
    throw std::logic_error("ConsoleMenu::readDate() is not written yet");
}

Time ConsoleMenu::readTime() {
    // TODO
    throw std::logic_error("ConsoleMenu::readTime() is not written yet");
}

void ConsoleMenu::showSchedule(const std::vector<Match*>& matches) {
    // TODO
    throw std::logic_error("ConsoleMenu::showSchedule() is not written yet");
}

void ConsoleMenu::showStandings() {
    // TODO
    throw std::logic_error("ConsoleMenu::showStandings() is not written yet");
}

void ConsoleMenu::showError(const std::string& message) {
    // TODO
    throw std::logic_error("ConsoleMenu::showError() is not written yet");
}

void ConsoleMenu::logout() {
    // TODO
    throw std::logic_error("ConsoleMenu::logout() is not written yet");
}
