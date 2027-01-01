#pragma once

#include <string>

enum class Weekday {
    SATURDAY,
    SUNDAY,
    MONDAY,
    TUESDAY,
    WEDNESDAY,
    THURSDAY,
    FRIDAY
};

// A calendar date, such as 2027-01-15.
class Date {
public:
    // Check: the date must exist, in the years 1 to 9999. Reject 2027-02-29, for example.
    Date(int year, int month, int day);

    // Returns a new date. This one does not change.
    // Check: the result is in the years 1 to 9999.
    Date addDays(int days) const;

    // Days from this date to the other one. Negative if the other one is earlier.
    int daysUntil(const Date& other) const;

    bool isBefore(const Date& other) const;
    bool equals(const Date& other) const;
    Weekday getWeekday() const;

    // YYYY-MM-DD, for example 2027-01-15.
    std::string toString() const;

private:
    int year;
    int month;
    int day;
};
