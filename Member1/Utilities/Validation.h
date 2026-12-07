#pragma once

#include <stdexcept>
#include <string>
#include "Date.h"

namespace HostelSystem {

    // Custom exception class for meaningful error reporting across modules
    class HostelException : public std::runtime_error {
    public:
        explicit HostelException(const std::string& message)
            : std::runtime_error(message) {}
    };

    namespace Validation {

        // Removes leading and trailing whitespace
        std::string trim(const std::string& text);

        // Returns true if text is empty or contains only whitespace
        bool isBlank(const std::string& text);

        // Validates that a phone number has 7 to 15 digits (optional leading '+')
        bool isValidPhone(const std::string& phone);

        // Validates student age (15 to 100)
        bool isValidAge(int age);

        // Generic integer range check
        bool isValidIntInRange(int value, int minVal, int maxVal);

        // Validates calendar date (day, month, year)
        bool isValidDate(const Date& date);

        // Checks if a string contains the field delimiter '|' used in text files
        bool containsDelimiter(const std::string& text, char delimiter = '|');

    } // namespace Validation

} // namespace HostelSystem
