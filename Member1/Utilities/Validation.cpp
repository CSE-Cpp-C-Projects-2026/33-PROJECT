#include "Validation.h"
#include <cctype>

namespace HostelSystem {
    namespace Validation {

        std::string trim(const std::string& text) {
            size_t start = 0;
            while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
                ++start;
            }

            size_t end = text.size();
            while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
                --end;
            }

            return text.substr(start, end - start);
        }

        bool isBlank(const std::string& text) {
            return trim(text).empty();
        }

        bool isValidPhone(const std::string& phone) {
            std::string cleaned = trim(phone);
            if (cleaned.empty()) {
                return false;
            }

            size_t startIdx = 0;
            if (cleaned[0] == '+') {
                if (cleaned.size() == 1) {
                    return false;
                }
                startIdx = 1;
            }

            int digitCount = 0;
            for (size_t i = startIdx; i < cleaned.size(); ++i) {
                unsigned char ch = static_cast<unsigned char>(cleaned[i]);
                if (std::isdigit(ch)) {
                    ++digitCount;
                } else if (ch != '-' && ch != ' ') {
                    return false;
                }
            }

            return digitCount >= 7 && digitCount <= 15;
        }

        bool isValidAge(int age) {
            return isValidIntInRange(age, 15, 100);
        }

        bool isValidIntInRange(int value, int minVal, int maxVal) {
            return value >= minVal && value <= maxVal;
        }

        bool isValidDate(const Date& date) {
            if (date.year < 1900 || date.year > 2100) {
                return false;
            }
            if (date.month < 1 || date.month > 12) {
                return false;
            }

            int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
            bool isLeap = (date.year % 4 == 0 && date.year % 100 != 0) || (date.year % 400 == 0);
            if (isLeap && date.month == 2) {
                daysInMonth[1] = 29;
            }

            return date.day >= 1 && date.day <= daysInMonth[date.month - 1];
        }

        bool containsDelimiter(const std::string& text, char delimiter) {
            return text.find(delimiter) != std::string::npos;
        }

    } // namespace Validation
} // namespace HostelSystem
