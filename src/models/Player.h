#pragma once

#include <string>

// A player in a team. Team::addPlayer() and League::addPlayer() check the shirt
// number and the ID, because those checks need the other players.
class Player {
public:
    // Check: the ID, name and position are not empty. Position is free text.
    Player(const std::string& id, const std::string& name, int shirtNumber,
           const std::string& position);

    std::string getId() const;
    std::string getName() const;
    int getShirtNumber() const;
    std::string getPosition() const;

private:
    std::string id;
    std::string name;
    int shirtNumber;
    std::string position;
};
