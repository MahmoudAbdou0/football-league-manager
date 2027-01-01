#include "Time.h"

#include <cstdlib>
#include <stdexcept>

using namespace std;

// Helpers used only in this file.
namespace {

const int MINUTES_PER_DAY = 24 * 60;

int toMinutes(int hour, int minute) {
    return hour * 60 + minute;
}

// Adds a leading zero, for example twoDigits(7) is "07".
string twoDigits(int value) {
    string text = to_string(value);
    if (value >= 0 && value < 10) {
        text = "0" + text;
    }
    return text;
}

}  // namespace

Time::Time(int hour, int minute) : hour(hour), minute(minute) {
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        throw invalid_argument(twoDigits(hour) + ":" + twoDigits(minute) +
                               " is not a valid time. Enter a time from 00:00 to 23:59.");
    }
}

int Time::minutesUntil(const Time& other) const {
    return toMinutes(other.hour, other.minute) - toMinutes(hour, minute);
}

Time Time::addMinutes(int minutes) const {
    int total = toMinutes(hour, minute) + minutes;
    // No wrapping past midnight: 23:50 plus 15 minutes would otherwise become
    // 00:05 and look earlier than a venue's closing time.
    if (total < 0 || total >= MINUTES_PER_DAY) {
        throw invalid_argument(toString() + (minutes >= 0 ? " plus " : " minus ") +
                               to_string(abs(minutes)) +
                               " minutes is not on the same day. A time must be from 00:00 to 23:59.");
    }
    return Time(total / 60, total % 60);
}

bool Time::isBefore(const Time& other) const {
    return toMinutes(hour, minute) < toMinutes(other.hour, other.minute);
}

string Time::toString() const {
    return twoDigits(hour) + ":" + twoDigits(minute);
}
