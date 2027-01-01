#include "Date.h"

#include <stdexcept>

Date::Date(int year, int month, int day) : year(year), month(month), day(day) {
    // TODO: reject dates that do not exist.
}

Date Date::addDays(int days) const {
    // TODO
    throw std::logic_error("Date::addDays() is not written yet");
}

int Date::daysUntil(const Date& other) const {
    // TODO
    throw std::logic_error("Date::daysUntil() is not written yet");
}

bool Date::isBefore(const Date& other) const {
    // TODO
    throw std::logic_error("Date::isBefore() is not written yet");
}

bool Date::equals(const Date& other) const {
    // TODO
    throw std::logic_error("Date::equals() is not written yet");
}

Weekday Date::getWeekday() const {
    // TODO
    throw std::logic_error("Date::getWeekday() is not written yet");
}

std::string Date::toString() const {
    // TODO
    throw std::logic_error("Date::toString() is not written yet");
}
