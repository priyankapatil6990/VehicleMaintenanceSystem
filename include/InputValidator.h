#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <string>
#include "Date.h"

class InputValidator {
public:
    // Integer validation
    static bool validateInteger(const std::string& input);
    static bool validateInteger(const std::string& input, int min, int max);
    static int parseInteger(const std::string& input);

    // Float validation
    static bool validateFloat(const std::string& input);
    static bool validateFloat(const std::string& input, float min, float max);
    static float parseFloat(const std::string& input);

    // Date validation
    static bool validateDate(const std::string& input);
    static Date parseDate(const std::string& input);

    // String validation
    static bool validateStringLength(const std::string& input, int minLength, int maxLength);
    static bool isEmpty(const std::string& input);
    static bool isNumeric(const std::string& input);
    static bool isAlphanumeric(const std::string& input);

    // Specific validations
    static bool validateVIN(const std::string& vin);
    static bool validateYear(int year);
    static bool validateMileage(int mileage);
    static bool validateMileage(int newMileage, int currentMileage);
    static bool validateCost(float cost);
    static bool validateMenuChoice(const std::string& input, int min, int max);

    // Sanitization
    static std::string sanitizeInput(const std::string& input);
    static std::string removeControlCharacters(const std::string& input);
    static std::string trimWhitespace(const std::string& input);
    static std::string limitLength(const std::string& input, int maxLength);
    static std::string escapeSpecialCharacters(const std::string& input);

    // Interactive validation with retry
    static int getValidatedInteger(const std::string& prompt, int min, int max);
    static float getValidatedFloat(const std::string& prompt, float min, float max);
    static std::string getValidatedString(const std::string& prompt, int minLen, int maxLen);
    static Date getValidatedDate(const std::string& prompt);
};

#endif // INPUTVALIDATOR_H
