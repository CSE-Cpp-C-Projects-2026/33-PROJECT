#pragma once
#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

namespace HostelSystem {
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
    class HostelException : public std::runtime_error {
    public: explicit HostelException(const std::string& msg) : std::runtime_error(msg) {}
    };
    namespace Validation {
        inline std::string trim(const std::string& t) {
            size_t s = 0, e = t.size();
            while (s < e && std::isspace(static_cast<unsigned char>(t[s]))) ++s;
            while (e > s && std::isspace(static_cast<unsigned char>(t[e - 1]))) --e;
            return t.substr(s, e - s);
        }
        inline bool isBlank(const std::string& t) { return trim(t).empty(); }
        inline bool isValidAge(int age) { return age >= 15 && age <= 100; }
        inline bool containsDelimiter(const std::string& t, char d = '|') { return t.find(d) != std::string::npos; }
        inline bool isValidPhone(const std::string& phone) {
            std::string p = trim(phone);
            size_t i = (!p.empty() && p[0] == '+') ? 1 : 0;
            if (p.empty() || (i == 1 && p.size() == 1)) return false;
            int digits = 0;
            for (; i < p.size(); ++i) {
                unsigned char ch = static_cast<unsigned char>(p[i]);
                if (std::isdigit(ch)) ++digits; else if (ch != '-' && ch != ' ') return false;
            }
            return digits >= 7 && digits <= 15;
        }
    }
}
