#pragma once

#include <optional>

#include "Date.h"
#include "Time.h"

class Referee;
class Team;
class Venue;

// One game between two teams. teamA is the home team and teamB the away team.
class Match {
public:
    // Check: teamA and teamB are different teams (BR-2).
    // The match has no ID, referee or score yet.
    Match(int round, Team* teamA, Team* teamB, Venue* venue, const Date& date,
          const Time& startTime, const Time& endTime);

    // Replaces any old score. League checks whether that is allowed (FR-25).
    // Check: neither score is negative (FR-24).
    void setResult(int scoreA, int scoreB);

    // True once a score is set.
    bool hasResult() const;

    // Only Referee::assignTo() calls this.
    void setReferee(Referee* referee);

    // Only Scheduler::placeMatches() calls this, after all matches are placed.
    void setId(int id);

    // 0 only while the schedule is being generated.
    int getId() const;
    int getRound() const;
    Date getDate() const;
    Time getStartTime() const;
    Time getEndTime() const;
    Team* getTeamA() const;
    Team* getTeamB() const;
    Venue* getVenue() const;

    // nullptr only while the schedule is being generated.
    Referee* getReferee() const;

    // Empty (std::nullopt) until a result is recorded.
    std::optional<int> getScoreA() const;
    std::optional<int> getScoreB() const;

private:
    int id = 0;
    int round;
    Date date;
    Time startTime;
    Time endTime;
    Team* teamA;                 // linked, never deleted here
    Team* teamB;                 // linked, never deleted here
    Venue* venue;                // linked, never deleted here
    Referee* referee = nullptr;  // linked, never deleted here
    std::optional<int> scoreA;
    std::optional<int> scoreB;
};
