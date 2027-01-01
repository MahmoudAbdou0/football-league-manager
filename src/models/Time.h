#pragma once

// Include this file by its path ("../models/Time.h"). Do not add src/models to
// the compiler's include folders: on Windows, Time.h would then hide the
// standard <time.h>.

#include <string>

// A time of day, such as 17:20.
class Time {
public:
    // Check: 00:00 to 23:59. Reject 24:00 and 17:60, for example.
    Time(int hour, int minute);

    // Minutes from this time to the other one. Negative if the other one is earlier.
    int minutesUntil(const Time& other) const;

    // Returns a new time. This one does not change.
    Time addMinutes(int minutes) const;

    bool isBefore(const Time& other) const;

    // HH:MM, for example 17:20.
    std::string toString() const;

private:
    int hour;
    int minute;
};
