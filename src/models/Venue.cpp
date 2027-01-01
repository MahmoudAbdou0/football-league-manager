#include "Venue.h"

#include <stdexcept>

Venue::Venue(const std::string& name, const std::string& location,
             const std::vector<Weekday>& availableDays, const Time& opensAt,
             const Time& closesAt)
    : name(name),
      location(location),
      availableDays(availableDays),
      opensAt(opensAt),
      closesAt(closesAt) {
    // TODO: reject empty values, and a closing time that is not after the opening time.
}

std::vector<Time> Venue::getSlots(const Date& date, int matchMinutes,
                                  int breakMinutes) const {
    // TODO
    throw std::logic_error("Venue::getSlots() is not written yet");
}

std::string Venue::getName() const {
    return name;
}

std::string Venue::getLocation() const {
    return location;
}
