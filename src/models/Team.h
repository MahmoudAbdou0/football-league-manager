#pragma once

#include <string>
#include <vector>

class Player;
class User;

// A team, its manager and its players.
// Owns its players: the destructor deletes them.
class Team {
public:
    Team(const std::string& name, User* manager);
    ~Team();

    // A copy would delete the same players twice, so copying is not allowed.
    Team(const Team&) = delete;
    Team& operator=(const Team&) = delete;

    // Only League::addPlayer() calls this. ConsoleMenu calls League::addPlayer().
    // Checks (FR-7):
    //  - the shirt number is from 1 to 99
    //  - no other player in this team has it
    // On success the team owns the player. If this throws, the caller still does.
    void addPlayer(Player* player);

    // Removes the player from the team and deletes the object (FR-10).
    // Check: a player with this ID is in the team.
    void removePlayer(const std::string& playerId);

    std::vector<Player*> getPlayers() const;
    std::string getName() const;
    User* getManager() const;

private:
    std::string name;
    User* manager;                 // linked, never deleted here
    std::vector<Player*> players;  // owned
};
