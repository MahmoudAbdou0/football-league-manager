#include "Match.h"

#include <stdexcept>

Match::Match(int round, Team* teamA, Team* teamB, Venue* venue, const Date& date,
             const Time& startTime, const Time& endTime)
    : round(round),
      date(date),
      startTime(startTime),
      endTime(endTime),
      teamA(teamA),
      teamB(teamB),
      venue(venue) {
    // TODO: reject a team playing itself (BR-2).
}

void Match::setResult(int scoreA, int scoreB) {
    // TODO
    throw std::logic_error("Match::setResult() is not written yet");
}

bool Match::hasResult() const {
    // TODO
    throw std::logic_error("Match::hasResult() is not written yet");
}

void Match::setReferee(Referee* referee) {
    // TODO
    throw std::logic_error("Match::setReferee() is not written yet");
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

std::optional<int> Match::getScoreA() const {
    return scoreA;
}

std::optional<int> Match::getScoreB() const {
    return scoreB;
}
