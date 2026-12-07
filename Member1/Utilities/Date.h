#pragma once

#include <string>
#include <sstream>
#include <iomanip>

namespace HostelSystem {

    // Simple Date structure matching the project Class Diagram
    struct Date {
        int day;
        int month;
        int year;

        Date() : day(1), month(1), year(2026) {}
        Date(int d, int m, int y) : day(d), month(m), year(y) {}

        // Converts Date to DD-MM-YYYY string
        std::string toString() const {
            std::ostringstream oss;
            oss << std::setfill('0') << std::setw(2) << day << "-"
                << std::setfill('0') << std::setw(2) << month << "-"
                << std::setw(4) << year;
            return oss.str();
        }
    };

} // namespace HostelSystem
