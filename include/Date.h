#ifndef DATE_H
#define DATE_H

#include <string>
#include <ctime>

class Date {
private:
    int day;
    int month;
    int year;

    bool isLeapYear(int y) const;
    int daysInMonth(int m, int y) const;

public:
    // Constructors
    Date();
    Date(int day, int month, int year);
    Date(const std::string& dateStr); // Format: MM/DD/YYYY

    // Static factory method
    static Date getCurrentDate();
    static Date fromString(const std::string& dateStr);

    // Getters
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    // Setters
    void setDay(int d);
    void setMonth(int m);
    void setYear(int y);

    // Date operations
    Date addDays(int days) const;
    Date addMonths(int months) const;
    Date addYears(int years) const;
    int daysBetween(const Date& other) const;

    // Validation
    bool isValid() const;

    // Comparison operators
    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>=(const Date& other) const;
    bool operator==(const Date& other) const;
    bool operator!=(const Date& other) const;

    // Arithmetic operators
    Date operator+(int days) const;
    Date operator-(int days) const;

    // Conversion
    std::string toString() const;        // MM/DD/YYYY
    std::string toFileString() const;    // YYYY-MM-DD for file storage
    int toJulianDay() const;
    static Date fromJulianDay(int julianDay);
};

#endif // DATE_H
