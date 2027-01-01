#pragma once

#include <string>
#include <vector>

#include "../models/Date.h"
#include "../models/Time.h"

class LeagueSystem;
class Match;
class User;

// The console screens in docs/menu-layout.md. This is the only class that prints
// or reads input, and it holds no league logic (NFR-10).
//
// When an operation is rejected, it throws std::invalid_argument or
// std::runtime_error. Catch the error here and pass its message to showError().
class ConsoleMenu {
public:
    explicit ConsoleMenu(LeagueSystem* system);

    // Shows the main menu, or the menu for the current user's role, until the
    // user chooses Exit (FR-31).
    void run();

private:
    void showMainMenu();
    void showOrganizerMenu();
    void showTeamManagerMenu();  // only the manager's own teams
    void showRefereeMenu();

    // Each of these asks again until the input is valid, and never crashes on
    // letters or empty text (FR-32, NFR-4).
    int readNumber(int min, int max);
    std::string readText();
    Date readDate();  // YYYY-MM-DD
    Time readTime();  // HH:MM

    // Also used for the filters and for a referee's own matches.
    void showSchedule(const std::vector<Match*>& matches);
    void showStandings();
    void showError(const std::string& message);

    // Clears currentUser so that someone else can log in.
    void logout();

    LeagueSystem* system;         // linked, never deleted here
    User* currentUser = nullptr;  // linked; nullptr when nobody is logged in
};
