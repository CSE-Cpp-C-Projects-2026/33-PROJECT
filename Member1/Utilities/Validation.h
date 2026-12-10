#pragma once
#include <cctype>
#include <stdexcept>
#include <string>

namespace HostelSystem {
    class HostelException : public std::runtime_error {
    public: explicit HostelException(const std::string& msg) : std::runtime_error(msg) {}
    };
    inline std::string trim_text(const std::string& text) {
        size_t s = 0, e = text.size();
        while (s < e && std::isspace(static_cast<unsigned char>(text[s]))) ++s;
        while (e > s && std::isspace(static_cast<unsigned char>(text[e - 1]))) --e;
        return text.substr(s, e - s);
    }
    inline bool is_blank(const std::string& text) { return trim_text(text).empty(); }
    inline bool is_valid_age(int age) { return age >= 15 && age <= 100; }
    inline bool has_pipe(const std::string& text) { return text.find('|') != std::string::npos; }
    inline bool is_valid_phone(const std::string& phone_number) {
        std::string p = trim_text(phone_number);
        if (p.size() < 7 || p.size() > 15) return false;
        for (char c : p) if (!std::isdigit(static_cast<unsigned char>(c)) && c != '+') return false;
        return true;
    }
}
