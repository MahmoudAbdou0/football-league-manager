#pragma once

#include <string>
#include <vector>

#include "Date.h"
#include "Standing.h"

class Match;
class Player;
class Referee;
class Team;
class User;
class Venue;

// The league: its settings, venues, teams, approved referees, schedule and
// standings. Owns its venues, teams, referees and matches: the destructor
// deletes them.
//
// Once the schedule exists, teams, venues and settings can't change. Players
// still can.
class League {
public:
    // The settings start with the default values below.
    // Check: the name is not empty.
    League(const std::string& name, const Date& startDate);
    ~League();

    // A copy would delete the same objects twice, so copying is not allowed.
    League(const League&) = delete;
    League& operator=(const League&) = delete;

    // Changes all five settings together (FR-1b).
    // Checks:
    //  - the schedule is not generated yet
    //  - matchMinutes is 1 or more; breakMinutes and minRestDays are 0 or more
    //  - minPlayers is 1 or more, and maxPlayers is not below minPlayers
    void updateSettings(int matchMinutes, int breakMinutes, int minRestDays,
                        int minPlayers, int maxPlayers);

    // Check: the schedule is not generated yet.
    // On success the league owns the venue. If this throws, the caller still does.
    void addVenue(Venue* venue);
    std::vector<Venue*> getVenues() const;

    // Creates the team, and adds it to the standings with zeros.
    // Checks:
    //  - the schedule is not generated yet
    //  - the name is not empty, and no other team has it (FR-5)
    //  - the manager's role is TEAM_MANAGER
    // The minimum number of players is checked later, in Scheduler::checkReady().
    void registerTeam(const std::string& name, User* manager);
    std::vector<Team*> getTeams() const;

    // Always add players through this method, never through Team::addPlayer().
    // Checks, before calling team->addPlayer(player):
    //  - the team has fewer than maxPlayers players (FR-8)
    //  - no team in the league has a player with this ID (FR-6a)
    // On success the team owns the player. If this throws, the caller still does.
    void addPlayer(Team* team, Player* player);

    // Creates a Referee for an approved account. Called by
    // LeagueSystem::approveUser() and LeagueSystem::createLeague().
    void addReferee(User* account);
    std::vector<Referee*> getReferees() const;  // FR-12

    // Creates a Scheduler, calls generate(this) and keeps the matches it returns.
    // Check: there is no schedule yet. It is generated only once.
    void generateSchedule();

    // All three return the matches in date and time order (FR-20).
    std::vector<Match*> getSchedule() const;
    std::vector<Match*> getMatchesByTeam(const Team* team) const;
    std::vector<Match*> getMatchesByRound(int round) const;

    // Returns nullptr if no match has this ID.
    Match* findMatch(int matchId) const;

    // The date of the last match (FR-19d).
    // Check: the schedule exists.
    Date getEndDate() const;

    // Sets the score, then calls updateStandings().
    // Checks:
    //  - the match exists (FR-24)
    //  - it has no result yet (FR-25)
    // Match::setResult() rejects negative scores.
    void recordResult(int matchId, int scoreA, int scoreB);

    // Same as recordResult(), but the match must already have a result.
    void editResult(int matchId, int scoreA, int scoreB);

    // Sorted by points, then goal difference, then goals scored (FR-27).
    // Includes every team, with zeros before its first result.
    std::vector<Standing> getStandings() const;

    std::string getName() const;
    Date getStartDate() const;
    int getMatchMinutes() const;
    int getBreakMinutes() const;
    int getMinRestDays() const;
    int getMinPlayers() const;
    int getMaxPlayers() const;

private:
    // Rebuilds the standings from zero: one Standing per team, then addResult()
    // for both teams of every match that has a result.
    void updateStandings();

    std::string name;
    Date startDate;
    int matchMinutes = 15;
    int breakMinutes = 5;
    int minRestDays = 2;
    int minPlayers = 5;
    int maxPlayers = 8;

    std::vector<Venue*> venues;       // owned
    std::vector<Team*> teams;         // owned
    std::vector<Referee*> referees;   // owned
    std::vector<Match*> schedule;     // owned
    std::vector<Standing> standings;  // plain values
};
