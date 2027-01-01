#pragma once

#include <vector>

class Match;
class User;

// An approved referee. The name and ID come from the linked user account.
class Referee {
public:
    explicit Referee(User* account);

    // True if none of this referee's matches overlaps the given one. Two matches
    // overlap if they are on the same date and each starts before the other ends.
    bool isFree(const Match* match) const;

    // Adds the match to this referee's list and calls match->setReferee(this),
    // so both sides always agree.
    // Check: isFree(match) (FR-14, BR-5).
    void assignTo(Match* match);

    std::vector<Match*> getMatches() const;  // FR-15
    User* getAccount() const;

private:
    User* account;                // linked, never deleted here
    std::vector<Match*> matches;  // linked, never deleted here
};
