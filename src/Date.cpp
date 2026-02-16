#include "Date.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <cmath>

// Helper methods
bool Date::isLeapYear(int y) const {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int Date::daysInMonth(int m, int y) const {
    static const int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeapYear(y)) {
        return 29;
    }
    return days[m];
}

// Constructors
Date::Date() : day(1), month(1), year(2000) {}

Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}

Date::Date(const std::string& dateStr) {
    // Expected format: MM/DD/YYYY
    if (dateStr.length() < 10) {
        day = 1; month = 1; year = 2000;
        return;
    }

    try {
        month = std::stoi(dateStr.substr(0, 2));
        day = std::stoi(dateStr.substr(3, 2));
        year = std::stoi(dateStr.substr(6, 4));
    } catch (...) {
        day = 1; month = 1; year = 2000;
    }
}

// Static factory methods
Date Date::getCurrentDate() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);
    return Date(localTime->tm_mday, localTime->tm_mon + 1, localTime->tm_year + 1900);
}

Date Date::fromString(const std::string& dateStr) {
    return Date(dateStr);
}

// Getters
int Date::getDay() const { return day; }
int Date::getMonth() const { return month; }
int Date::getYear() const { return year; }

// Setters
void Date::setDay(int d) { day = d; }
void Date::setMonth(int m) { month = m; }
void Date::setYear(int y) { year = y; }

// Date operations
Date Date::addDays(int days) const {
    return fromJulianDay(toJulianDay() + days);
}

Date Date::addMonths(int months) const {
    int newMonth = month + months;
    int newYear = year;

    while (newMonth > 12) {
        newMonth -= 12;
        newYear++;
    }
    while (newMonth < 1) {
        newMonth += 12;
        newYear--;
    }

    int newDay = day;
    int maxDay = daysInMonth(newMonth, newYear);
    if (newDay > maxDay) {
        newDay = maxDay;
    }

    return Date(newDay, newMonth, newYear);
}

Date Date::addYears(int years) const {
    int newYear = year + years;
    int newDay = day;

    // Handle Feb 29 in non-leap year
    if (month == 2 && day == 29 && !isLeapYear(newYear)) {
        newDay = 28;
    }

    return Date(newDay, month, newYear);
}

int Date::daysBetween(const Date& other) const {
    return other.toJulianDay() - toJulianDay();
}

// Validation
bool Date::isValid() const {
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > daysInMonth(month, year)) return false;
    return true;
}

// Comparison operators
bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator>(const Date& other) const {
    return other < *this;
}

bool Date::operator<=(const Date& other) const {
    return !(other < *this);
}

bool Date::operator>=(const Date& other) const {
    return !(*this < other);
}

bool Date::operator==(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}

bool Date::operator!=(const Date& other) const {
    return !(*this == other);
}

// Arithmetic operators
Date Date::operator+(int days) const {
    return addDays(days);
}

Date Date::operator-(int days) const {
    return addDays(-days);
}

// Conversion
std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << month << "/"
        << std::setfill('0') << std::setw(2) << day << "/"
        << std::setfill('0') << std::setw(4) << year;
    return oss.str();
}

std::string Date::toFileString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << year << "-"
        << std::setfill('0') << std::setw(2) << month << "-"
        << std::setfill('0') << std::setw(2) << day;
    return oss.str();
}

int Date::toJulianDay() const {
    int a = (14 - month) / 12;
    int y = year + 4800 - a;
    int m = month + 12 * a - 3;

    return day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045;
}

Date Date::fromJulianDay(int julianDay) {
    int a = julianDay + 32044;
    int b = (4 * a + 3) / 146097;
    int c = a - (146097 * b) / 4;
    int d = (4 * c + 3) / 1461;
    int e = c - (1461 * d) / 4;
    int m = (5 * e + 2) / 153;

    int day = e - (153 * m + 2) / 5 + 1;
    int month = m + 3 - 12 * (m / 10);
    int year = 100 * b + d - 4800 + m / 10;

    return Date(day, month, year);
}
