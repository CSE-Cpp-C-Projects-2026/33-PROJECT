#pragma once
#include "../Student/Student.h"
#include "../Utilities/Validation.h"
#include <fstream>
#include <sstream>
#include <vector>

namespace HostelSystem {
    class FileManager {
        static void write_str(std::ofstream& out, const std::string& s) {
            size_t len = s.size(); out.write(reinterpret_cast<const char*>(&len), sizeof(len));
            if (len > 0) out.write(s.data(), static_cast<std::streamsize>(len));
        }
        static std::string read_str(std::ifstream& in) {
            size_t len = 0; in.read(reinterpret_cast<char*>(&len), sizeof(len));
            if (!in || len > 100000) throw HostelException("Corrupted binary string.");
            std::string s(len, '\0'); if (len > 0) in.read(&s[0], static_cast<std::streamsize>(len));
            if (!in) throw HostelException("Unexpected EOF."); return s;
        }
    public:
        void save_text(const std::vector<Student>& list, const std::string& path) const {
            std::ofstream out(path); if (!out) throw HostelException("Cannot open " + path);
            for (const auto& s : list) out << s.person_id << "|" << s.full_name << "|" << s.phone_number << "|" << s.student_age << "|" << s.department_name << "|" << s.hostel_choice << "\n";
        }
        std::vector<Student> load_text(const std::string& path) const {
            std::ifstream in(path); if (!in) { std::cout << "[Info] Missing " << path << "\n"; return {}; }
            std::vector<Student> list; std::string line;
            try {
                while (std::getline(in, line)) {
                    if (is_blank(line)) continue;
                    std::stringstream ss(line); std::string id, n, p, a, d, pr;
                    if (!std::getline(ss, id, '|') || !std::getline(ss, n, '|') || !std::getline(ss, p, '|') ||
                        !std::getline(ss, a, '|') || !std::getline(ss, d, '|') || !std::getline(ss, pr))
                        throw HostelException("Malformed record.");
                    list.emplace_back(id, n, p, std::stoi(a), d, pr);
                }
            } catch (const std::exception& ex) { throw HostelException(std::string("Load error: ") + ex.what()); }
            return list;
        }
        void save_binary(const std::vector<Student>& list, const std::string& path) const {
            std::ofstream out(path, std::ios::binary); if (!out) throw HostelException("Cannot open " + path);
            size_t count = list.size(); out.write(reinterpret_cast<const char*>(&count), sizeof(count));
            for (const auto& s : list) {
                write_str(out, s.person_id); write_str(out, s.full_name); write_str(out, s.phone_number);
                out.write(reinterpret_cast<const char*>(&s.student_age), sizeof(s.student_age));
                write_str(out, s.department_name); write_str(out, s.hostel_choice);
            }
        }
        std::vector<Student> load_binary(const std::string& path) const {
            std::ifstream in(path, std::ios::binary); if (!in) { std::cout << "[Info] Missing " << path << "\n"; return {}; }
            std::vector<Student> list;
            try {
                size_t count = 0; in.read(reinterpret_cast<char*>(&count), sizeof(count));
                if (!in || count > 100000) throw HostelException("Invalid count.");
                for (size_t i = 0; i < count; ++i) {
                    std::string id = read_str(in), n = read_str(in), p = read_str(in);
                    int age = 0; in.read(reinterpret_cast<char*>(&age), sizeof(age));
                    std::string d = read_str(in), pr = read_str(in);
                    list.emplace_back(id, n, p, age, d, pr);
                }
            } catch (const std::exception&) { throw; }
            return list;
        }
    };
}
