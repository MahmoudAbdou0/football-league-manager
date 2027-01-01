#pragma once

#include <string>
#include <vector>

#include "Date.h"
#include "Time.h"

// A place to play. It has one opening time range for all its available days.
class Venue {
public:
    // Checks:
    //  - the name and location are not empty
    //  - closesAt is later than opensAt (a venue can't stay open past midnight)
    Venue(const std::string& name, const std::string& location,
          const std::vector<Weekday>& availableDays, const Time& opensAt,
          const Time& closesAt);

    // The start times available on this date, earliest first (FR-19a).
    //  - Empty if the venue is closed on that weekday.
    //  - Starts at opensAt and repeats every matchMinutes + breakMinutes.
    //  - The match must end by closesAt; the break after it does not have to.
    // Example: 17:00 to 18:00 with 15 + 5 minutes gives 17:00, 17:20 and 17:40.
    std::vector<Time> getSlots(const Date& date, int matchMinutes, int breakMinutes) const;

    std::string getName() const;
    std::string getLocation() const;

private:
    std::string name;
    std::string location;
    std::vector<Weekday> availableDays;
    Time opensAt;
    Time closesAt;
};
