#pragma once

#include <vector>

#include "../models/Date.h"

class League;
class Match;
class Referee;
class Team;

// Builds the schedule and assigns the referees. It stores no data and never
// prints or reads input. See docs/scheduling-decisions.md for examples.
class Scheduler {
public:
    // Calls checkReady(), placeMatches(), then assignReferees().
    // Returns new matches that the caller (League) owns. If a step throws, delete
    // the matches created so far first, and leave the league unchanged (NFR-5).
    std::vector<Match*> generate(League* league);

private:
    // Runs every check, then throws one error that lists all the problems:
    //  - at least 2 teams (FR-2)
    //  - every team has minPlayers to maxPlayers players (FR-9, FR-1b)
    //  - at least one venue has a usable slot within 7 days of the start (FR-19c)
    //  - at least one referee (needed for FR-19b)
    void checkReady(const League* league);

    // Single round-robin: every team plays every other team once (FR-16).
    // Each match goes in the earliest slot, from the start date on, where:
    //  - canPlay() is true for both teams
    //  - the venue has no other match at that time (FR-19)
    //  - fewer matches overlap it than there are referees (FR-19b)
    // After placing them all, sorts the matches by date, time and venue, and numbers
    // them from 1 with Match::setId(). Returns them in that order.
    std::vector<Match*> placeMatches(const League* league);

    // False if the team has a match in `placed` that is minRestDays days or fewer
    // away from this date, before or after it (FR-17, FR-18). With 2 rest days, a
    // team that plays on Monday can play again on Thursday.
    bool canPlay(const Team* team, const Date& date, const std::vector<Match*>& placed,
                 int minRestDays);

    // In date and time order, gives each match the free referee with the fewest
    // matches, using Referee::assignTo() (FR-13a). On a tie, the first in the list.
    void assignReferees(const std::vector<Match*>& matches,
                        const std::vector<Referee*>& referees);
};
