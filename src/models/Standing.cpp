#include "Standing.h"

#include <stdexcept>

Standing::Standing(Team* team) : team(team) {}

void Standing::addResult(int scored, int conceded) {
    // TODO
    throw std::logic_error("Standing::addResult() is not written yet");
}

int Standing::getGoalDifference() const {
    // TODO
    throw std::logic_error("Standing::getGoalDifference() is not written yet");
}

int Standing::getPoints() const {
    // TODO
    throw std::logic_error("Standing::getPoints() is not written yet");
}

Team* Standing::getTeam() const {
    return team;
}

int Standing::getPlayed() const {
    return played;
}

int Standing::getWon() const {
    return won;
}

int Standing::getDrawn() const {
    return drawn;
}

int Standing::getLost() const {
    return lost;
}

int Standing::getGoalsFor() const {
    return goalsFor;
}

int Standing::getGoalsAgainst() const {
    return goalsAgainst;
}
