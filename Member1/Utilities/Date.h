#pragma once
#include <iomanip>
#include <sstream>
#include <string>

namespace HostelSystem {
    // Simple Date structure matching the Class Diagram
    struct Date {
        int day = 1, month = 1, year = 2026;
        Date() = default;
        Date(int d, int m, int y) : day(d), month(m), year(y) {}
        bool isValid() const {
            if (year < 1900 || year > 2100 || month < 1 || month > 12) return false;
            int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
            if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)) days[1] = 29;
            return day >= 1 && day <= days[month - 1];
        }
        std::string toString() const {
            std::ostringstream oss;
            oss << std::setfill('0') << std::setw(2) << day << "-" << std::setw(2) << month << "-" << std::setw(4) << year;
            return oss.str();
        }
    };
}
