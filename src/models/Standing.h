#pragma once

class Team;

// One team's row in the league table. All counts start at 0.
// This is a plain value: League keeps a std::vector<Standing>, without pointers.
class Standing {
public:
    explicit Standing(Team* team);

    // Adds one match: played, goals, and won, drawn or lost.
    void addResult(int scored, int conceded);

    // goalsFor - goalsAgainst
    int getGoalDifference() const;

    // 3 for a win, 1 for a draw, 0 for a loss (BR-3).
    int getPoints() const;

    Team* getTeam() const;
    int getPlayed() const;
    int getWon() const;
    int getDrawn() const;
    int getLost() const;
    int getGoalsFor() const;
    int getGoalsAgainst() const;

private:
    Team* team;  // linked, never deleted here
    int played = 0;
    int won = 0;
    int drawn = 0;
    int lost = 0;
    int goalsFor = 0;
    int goalsAgainst = 0;
};
