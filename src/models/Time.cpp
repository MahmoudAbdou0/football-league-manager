#include "Time.h"

#include <stdexcept>

Time::Time(int hour, int minute) : hour(hour), minute(minute) {
    // TODO: reject times outside 00:00 to 23:59.
}

int Time::minutesUntil(const Time& other) const {
    // TODO
    throw std::logic_error("Time::minutesUntil() is not written yet");
}

Time Time::addMinutes(int minutes) const {
    // TODO
    throw std::logic_error("Time::addMinutes() is not written yet");
}

bool Time::isBefore(const Time& other) const {
    // TODO
    throw std::logic_error("Time::isBefore() is not written yet");
}

std::string Time::toString() const {
    // TODO
    throw std::logic_error("Time::toString() is not written yet");
}
