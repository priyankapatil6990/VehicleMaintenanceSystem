#ifndef DATECALCULATOR_H
#define DATECALCULATOR_H

#include "Date.h"

class DateCalculator {
public:
    // Date calculations
    static Date calculateNextDueDate(const Date& lastService, int intervalDays);
    static int calculateNextDueMileage(int currentMileage, int intervalMiles);

    // Date comparisons
    static int daysBetween(const Date& d1, const Date& d2);
    static bool isOverdue(const Date& dueDate, const Date& currentDate);
    static bool isOverdueByMileage(int dueMileage, int currentMileage);
    static bool isWithinDays(const Date& dueDate, const Date& currentDate, int threshold);
    static bool isWithinMiles(int dueMileage, int currentMileage, int threshold);

    // Validation
    static bool isValidFutureDate(const Date& date);
    static bool isDateInRange(const Date& date, const Date& start, const Date& end);

    // Utility
    static Date addDays(const Date& date, int days);
    static Date subtractDays(const Date& date, int days);
};

#endif // DATECALCULATOR_H
