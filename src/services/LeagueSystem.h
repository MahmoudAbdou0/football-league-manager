#pragma once

#include <string>
#include <vector>

#include "../models/User.h"

class Date;
class League;

// Holds the accounts and the league.
// Owns the users and the league: the destructor deletes them.
class LeagueSystem {
public:
    // Creates the organizer account: ID "admin", already approved (FR-34a).
    LeagueSystem();
    ~LeagueSystem();

    // A copy would delete the same objects twice, so copying is not allowed.
    LeagueSystem(const LeagueSystem&) = delete;
    LeagueSystem& operator=(const LeagueSystem&) = delete;

    // Adds a PENDING account.
    // Checks:
    //  - the ID and name are not empty, and no other user has the ID
    //  - the role is TEAM_MANAGER or REFEREE, never ORGANIZER
    void signUp(const std::string& id, const std::string& name, Role role);

    // Sets the status to APPROVED. If the user is a referee and the league exists,
    // also calls league->addReferee().
    // Check: the user exists and is PENDING.
    void approveUser(const std::string& id);

    // Sets the status to REJECTED.
    // Check: the user exists and is PENDING.
    void rejectUser(const std::string& id);

    std::vector<User*> getPendingUsers() const;

    // Returns the user with this ID.
    // Checks, each with its own message: the account exists, is not PENDING and
    // is not REJECTED.
    User* login(const std::string& id);

    // Creates the league, then adds every referee approved before it existed.
    // Check: there is no league yet.
    void createLeague(const std::string& name, const Date& startDate);

    // Returns nullptr until the league is created.
    League* getLeague() const;

private:
    // Returns nullptr if no user has this ID.
    User* findUser(const std::string& id) const;

    std::vector<User*> users;  // owned
    League* league = nullptr;  // owned
};
