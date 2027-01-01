#include "Date.h"

#include <stdexcept>

using namespace std;

// Helpers used only in this file.
namespace {

const int FIRST_YEAR = 1;
const int LAST_YEAR = 9999;  // so toString() always has four digits for the year

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int year, int month) {
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

// Counts the days from 0001-01-01 (day 0) to this date. Working with one number
// makes adding days, counting days between dates and finding the weekday simple.
long long toDayNumber(int year, int month, int day) {
    long long yearsBefore = year - 1;
    long long days = yearsBefore * 365 + yearsBefore / 4 - yearsBefore / 100 + yearsBefore / 400;
    for (int m = 1; m < month; m++) {
        days += daysInMonth(year, m);
    }
    return days + day - 1;
}

// The opposite of toDayNumber().
void fromDayNumber(long long dayNumber, int& year, int& month, int& day) {
    // A year has at most 366 days, so this first guess is never past the real year.
    year = static_cast<int>(dayNumber / 366) + 1;
    while (toDayNumber(year + 1, 1, 1) <= dayNumber) {
        year++;
    }
    month = 1;
    while (month < 12 && toDayNumber(year, month + 1, 1) <= dayNumber) {
        month++;
    }
    day = static_cast<int>(dayNumber - toDayNumber(year, month, 1)) + 1;
}

// Adds leading zeros, for example pad(7, 2) is "07".
string pad(int value, size_t width) {
    string text = to_string(value);
    while (text.size() < width) {
        text = "0" + text;
    }
    return text;
}

}  // namespace

Date::Date(int year, int month, int day) : year(year), month(month), day(day) {
    if (year < FIRST_YEAR || year > LAST_YEAR || month < 1 || month > 12 || day < 1 ||
        day > daysInMonth(year, month)) {
        throw invalid_argument(pad(year, 4) + "-" + pad(month, 2) + "-" + pad(day, 2) +
                               " is not a real date. Enter a date that exists, as YYYY-MM-DD.");
    }
}

Date Date::addDays(int days) const {
    long long result = toDayNumber(year, month, day) + days;
    if (result < 0 || result > toDayNumber(LAST_YEAR, 12, 31)) {
        throw invalid_argument("The date would be outside the years 1 to 9999.");
    }
    int newYear;
    int newMonth;
    int newDay;
    fromDayNumber(result, newYear, newMonth, newDay);
    return Date(newYear, newMonth, newDay);
}

int Date::daysUntil(const Date& other) const {
    return static_cast<int>(toDayNumber(other.year, other.month, other.day) -
                            toDayNumber(year, month, day));
}

bool Date::isBefore(const Date& other) const {
    if (year != other.year) {
        return year < other.year;
    }
    if (month != other.month) {
        return month < other.month;
    }
    return day < other.day;
}

bool Date::equals(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}

Weekday Date::getWeekday() const {
    // Day 0, 0001-01-01, was a Monday. Weekday counts from SATURDAY (0), so
    // Monday is 2.
    int index = static_cast<int>((toDayNumber(year, month, day) + 2) % 7);
    return static_cast<Weekday>(index);
}

string Date::toString() const {
    return pad(year, 4) + "-" + pad(month, 2) + "-" + pad(day, 2);
}
