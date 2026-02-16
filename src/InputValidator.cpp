#include "InputValidator.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>
#include <ctime>

// Integer validation
bool InputValidator::validateInteger(const std::string& input) {
    if (input.empty()) return false;

    size_t start = 0;
    if (input[0] == '-' || input[0] == '+') {
        start = 1;
    }

    if (start >= input.length()) return false;

    for (size_t i = start; i < input.length(); i++) {
        if (!std::isdigit(input[i])) return false;
    }
    return true;
}

bool InputValidator::validateInteger(const std::string& input, int min, int max) {
    if (!validateInteger(input)) return false;

    try {
        int value = std::stoi(input);
        return value >= min && value <= max;
    } catch (...) {
        return false;
    }
}

int InputValidator::parseInteger(const std::string& input) {
    return std::stoi(input);
}

// Float validation
bool InputValidator::validateFloat(const std::string& input) {
    if (input.empty()) return false;

    bool hasDecimal = false;
    size_t start = 0;
    if (input[0] == '-' || input[0] == '+') {
        start = 1;
    }

    if (start >= input.length()) return false;

    for (size_t i = start; i < input.length(); i++) {
        if (input[i] == '.') {
            if (hasDecimal) return false;
            hasDecimal = true;
        } else if (!std::isdigit(input[i])) {
            return false;
        }
    }
    return true;
}

bool InputValidator::validateFloat(const std::string& input, float min, float max) {
    if (!validateFloat(input)) return false;

    try {
        float value = std::stof(input);
        return value >= min && value <= max;
    } catch (...) {
        return false;
    }
}

float InputValidator::parseFloat(const std::string& input) {
    return std::stof(input);
}

// Date validation
bool InputValidator::validateDate(const std::string& input) {
    // Expected format: MM/DD/YYYY
    if (input.length() != 10) return false;
    if (input[2] != '/' || input[5] != '/') return false;

    try {
        int month = std::stoi(input.substr(0, 2));
        int day = std::stoi(input.substr(3, 2));
        int year = std::stoi(input.substr(6, 4));

        if (month < 1 || month > 12) return false;
        if (day < 1 || day > 31) return false;
        if (year < 1900 || year > 2100) return false;

        // Validate day based on month
        static const int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int maxDay = daysInMonth[month];

        // Leap year check for February
        if (month == 2) {
            bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            if (isLeap) maxDay = 29;
        }

        if (day > maxDay) return false;

        return true;
    } catch (...) {
        return false;
    }
}

Date InputValidator::parseDate(const std::string& input) {
    int month = std::stoi(input.substr(0, 2));
    int day = std::stoi(input.substr(3, 2));
    int year = std::stoi(input.substr(6, 4));
    return Date(day, month, year);
}

// String validation
bool InputValidator::validateStringLength(const std::string& input, int minLength, int maxLength) {
    int len = static_cast<int>(input.length());
    return len >= minLength && len <= maxLength;
}

bool InputValidator::isEmpty(const std::string& input) {
    return input.empty() || input.find_first_not_of(" \t\n\r") == std::string::npos;
}

bool InputValidator::isNumeric(const std::string& input) {
    if (input.empty()) return false;
    return std::all_of(input.begin(), input.end(), ::isdigit);
}

bool InputValidator::isAlphanumeric(const std::string& input) {
    if (input.empty()) return false;
    return std::all_of(input.begin(), input.end(), ::isalnum);
}

// Specific validations
bool InputValidator::validateVIN(const std::string& vin) {
    if (vin.length() != 17) return false;

    // VIN should be alphanumeric, no I, O, Q
    for (char c : vin) {
        if (!std::isalnum(c)) return false;
        if (c == 'I' || c == 'O' || c == 'Q' ||
            c == 'i' || c == 'o' || c == 'q') return false;
    }
    return true;
}

bool InputValidator::validateYear(int year) {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);
    int currentYear = localTime->tm_year + 1900;

    return year >= 1900 && year <= currentYear + 1;
}

bool InputValidator::validateMileage(int mileage) {
    return mileage >= 0 && mileage < 1000000;
}

bool InputValidator::validateMileage(int newMileage, int currentMileage) {
    return newMileage >= currentMileage && newMileage < 1000000;
}

bool InputValidator::validateCost(float cost) {
    return cost >= 0.0f && cost < 1000000.0f;
}

bool InputValidator::validateMenuChoice(const std::string& input, int min, int max) {
    return validateInteger(input, min, max);
}

// Sanitization
std::string InputValidator::sanitizeInput(const std::string& input) {
    std::string result = removeControlCharacters(input);
    result = trimWhitespace(result);
    return result;
}

std::string InputValidator::removeControlCharacters(const std::string& input) {
    std::string result;
    result.reserve(input.length());

    for (char c : input) {
        if (c >= 32 || c == '\t') {  // Keep printable chars and tab
            result += c;
        }
    }
    return result;
}

std::string InputValidator::trimWhitespace(const std::string& input) {
    size_t start = input.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";

    size_t end = input.find_last_not_of(" \t\n\r");
    return input.substr(start, end - start + 1);
}

std::string InputValidator::limitLength(const std::string& input, int maxLength) {
    if (static_cast<int>(input.length()) <= maxLength) {
        return input;
    }
    return input.substr(0, maxLength);
}

std::string InputValidator::escapeSpecialCharacters(const std::string& input) {
    std::string result;
    result.reserve(input.length());

    for (char c : input) {
        if (c == '|') {
            result += "\\|";
        } else if (c == '\\') {
            result += "\\\\";
        } else {
            result += c;
        }
    }
    return result;
}

// Interactive validation with retry
int InputValidator::getValidatedInteger(const std::string& prompt, int min, int max) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        input = trimWhitespace(input);

        if (validateInteger(input, min, max)) {
            return parseInteger(input);
        }

        std::cout << "Invalid input. Please enter a number between "
                  << min << " and " << max << ".\n";
    }
}

float InputValidator::getValidatedFloat(const std::string& prompt, float min, float max) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        input = trimWhitespace(input);

        if (validateFloat(input, min, max)) {
            return parseFloat(input);
        }

        std::cout << "Invalid input. Please enter a number between "
                  << min << " and " << max << ".\n";
    }
}

std::string InputValidator::getValidatedString(const std::string& prompt, int minLen, int maxLen) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        input = sanitizeInput(input);

        if (validateStringLength(input, minLen, maxLen)) {
            return input;
        }

        std::cout << "Invalid input. Please enter between "
                  << minLen << " and " << maxLen << " characters.\n";
    }
}

Date InputValidator::getValidatedDate(const std::string& prompt) {
    std::string input;
    while (true) {
        std::cout << prompt << " (MM/DD/YYYY): ";
        std::getline(std::cin, input);
        input = trimWhitespace(input);

        if (validateDate(input)) {
            return parseDate(input);
        }

        std::cout << "Invalid date. Please use format MM/DD/YYYY (e.g., 01/15/2024).\n";
    }
}
