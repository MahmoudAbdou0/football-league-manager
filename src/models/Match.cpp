#include "Match.h"

#include <stdexcept>

using namespace std;

Match::Match(int round, Team* teamA, Team* teamB, Venue* venue, const Date& date,
             const Time& startTime, const Time& endTime)
    : round(round),
      date(date),
      startTime(startTime),
      endTime(endTime),
      teamA(teamA),
      teamB(teamB),
      venue(venue) {
    if (teamA == teamB) {
        throw invalid_argument("A team can't play against itself. Choose two different teams.");
    }
}

void Match::setResult(int scoreA, int scoreB) {
    // Check both scores before changing anything, so a rejected result leaves the old one.
    if (scoreA < 0 || scoreB < 0) {
        throw invalid_argument("Goals cannot be negative. Enter 0 or more.");
    }
    this->scoreA = scoreA;
    this->scoreB = scoreB;
}

bool Match::hasResult() const {
    return scoreA.has_value() && scoreB.has_value();
}

void Match::setReferee(Referee* referee) {
    this->referee = referee;
}

void Match::setId(int id) {
    this->id = id;
}

int Match::getId() const {
    return id;
}

int Match::getRound() const {
    return round;
}

Date Match::getDate() const {
    return date;
}

Time Match::getStartTime() const {
    return startTime;
}

Time Match::getEndTime() const {
    return endTime;
}

Team* Match::getTeamA() const {
    return teamA;
}

Team* Match::getTeamB() const {
    return teamB;
}

Venue* Match::getVenue() const {
    return venue;
}

Referee* Match::getReferee() const {
    return referee;
}

optional<int> Match::getScoreA() const {
    return scoreA;
}

optional<int> Match::getScoreB() const {
    return scoreB;
}
