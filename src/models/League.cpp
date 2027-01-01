#include "League.h"

#include <stdexcept>

#include "../services/Scheduler.h"
#include "Match.h"
#include "Player.h"
#include "Referee.h"
#include "Team.h"
#include "User.h"
#include "Venue.h"

League::League(const std::string& name, const Date& startDate)
    : name(name), startDate(startDate) {
    // TODO: reject an empty name.
}

League::~League() {
    for (Match* match : schedule) {
        delete match;
    }
    for (Referee* referee : referees) {
        delete referee;
    }
    for (Team* team : teams) {
        delete team;
    }
    for (Venue* venue : venues) {
        delete venue;
    }
}

void League::updateSettings(int matchMinutes, int breakMinutes, int minRestDays,
                            int minPlayers, int maxPlayers) {
    // TODO
    throw std::logic_error("League::updateSettings() is not written yet");
}

void League::addVenue(Venue* venue) {
    // TODO
    throw std::logic_error("League::addVenue() is not written yet");
}

std::vector<Venue*> League::getVenues() const {
    return venues;
}

void League::registerTeam(const std::string& name, User* manager) {
    // TODO
    throw std::logic_error("League::registerTeam() is not written yet");
}

std::vector<Team*> League::getTeams() const {
    return teams;
}

void League::addPlayer(Team* team, Player* player) {
    // TODO
    throw std::logic_error("League::addPlayer() is not written yet");
}

void League::addReferee(User* account) {
    // TODO
    throw std::logic_error("League::addReferee() is not written yet");
}

std::vector<Referee*> League::getReferees() const {
    return referees;
}

void League::generateSchedule() {
    // TODO
    throw std::logic_error("League::generateSchedule() is not written yet");
}

std::vector<Match*> League::getSchedule() const {
    return schedule;
}

std::vector<Match*> League::getMatchesByTeam(const Team* team) const {
    // TODO
    throw std::logic_error("League::getMatchesByTeam() is not written yet");
}

std::vector<Match*> League::getMatchesByRound(int round) const {
    // TODO
    throw std::logic_error("League::getMatchesByRound() is not written yet");
}

Match* League::findMatch(int matchId) const {
    // TODO
    throw std::logic_error("League::findMatch() is not written yet");
}

Date League::getEndDate() const {
    // TODO
    throw std::logic_error("League::getEndDate() is not written yet");
}

void League::recordResult(int matchId, int scoreA, int scoreB) {
    // TODO
    throw std::logic_error("League::recordResult() is not written yet");
}

void League::editResult(int matchId, int scoreA, int scoreB) {
    // TODO
    throw std::logic_error("League::editResult() is not written yet");
}

std::vector<Standing> League::getStandings() const {
    // TODO
    throw std::logic_error("League::getStandings() is not written yet");
}

std::string League::getName() const {
    return name;
}

Date League::getStartDate() const {
    return startDate;
}

int League::getMatchMinutes() const {
    return matchMinutes;
}

int League::getBreakMinutes() const {
    return breakMinutes;
}

int League::getMinRestDays() const {
    return minRestDays;
}

int League::getMinPlayers() const {
    return minPlayers;
}

int League::getMaxPlayers() const {
    return maxPlayers;
}

void League::updateStandings() {
    // TODO
    throw std::logic_error("League::updateStandings() is not written yet");
}
