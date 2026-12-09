#pragma once
#include <cctype>
#include <stdexcept>
#include <string>
#include "Date.h"

namespace HostelSystem {
    // Custom exception for meaningful error messages and rethrowing
    class HostelException : public std::runtime_error {
    public:
        explicit HostelException(const std::string& msg) : std::runtime_error(msg) {}
    };

    namespace Validation {
        inline std::string trim(const std::string& text) {
            size_t s = 0, e = text.size();
            while (s < e && std::isspace(static_cast<unsigned char>(text[s]))) ++s;
            while (e > s && std::isspace(static_cast<unsigned char>(text[e - 1]))) --e;
            return text.substr(s, e - s);
        }
        inline bool isBlank(const std::string& text) { return trim(text).empty(); }
        inline bool isValidAge(int age) { return age >= 15 && age <= 100; }
        inline bool isValidDate(const Date& d) { return d.isValid(); }
        inline bool containsDelimiter(const std::string& text, char delim = '|') { return text.find(delim) != std::string::npos; }
        inline bool isValidPhone(const std::string& phone) {
            std::string p = trim(phone);
            size_t i = (!p.empty() && p[0] == '+') ? 1 : 0;
            if (p.empty() || (i == 1 && p.size() == 1)) return false;
            int digits = 0;
            for (; i < p.size(); ++i) {
                unsigned char ch = static_cast<unsigned char>(p[i]);
                if (std::isdigit(ch)) ++digits;
                else if (ch != '-' && ch != ' ') return false;
            }
            return digits >= 7 && digits <= 15;
        }
    }
}
