#include "DateCalculator.h"

// Date calculations
Date DateCalculator::calculateNextDueDate(const Date& lastService, int intervalDays) {
    return lastService.addDays(intervalDays);
}

int DateCalculator::calculateNextDueMileage(int currentMileage, int intervalMiles) {
    return currentMileage + intervalMiles;
}

// Date comparisons
int DateCalculator::daysBetween(const Date& d1, const Date& d2) {
    return d1.daysBetween(d2);
}

bool DateCalculator::isOverdue(const Date& dueDate, const Date& currentDate) {
    return currentDate > dueDate;
}

bool DateCalculator::isOverdueByMileage(int dueMileage, int currentMileage) {
    return currentMileage > dueMileage;
}

bool DateCalculator::isWithinDays(const Date& dueDate, const Date& currentDate, int threshold) {
    int days = currentDate.daysBetween(dueDate);
    return days >= 0 && days <= threshold;
}

bool DateCalculator::isWithinMiles(int dueMileage, int currentMileage, int threshold) {
    int miles = dueMileage - currentMileage;
    return miles >= 0 && miles <= threshold;
}

// Validation
bool DateCalculator::isValidFutureDate(const Date& date) {
    Date today = Date::getCurrentDate();
    return date >= today && date.isValid();
}

bool DateCalculator::isDateInRange(const Date& date, const Date& start, const Date& end) {
    return date >= start && date <= end;
}

// Utility
Date DateCalculator::addDays(const Date& date, int days) {
    return date.addDays(days);
}

Date DateCalculator::subtractDays(const Date& date, int days) {
    return date.addDays(-days);
}
