#pragma once
#include "../Student/Student.h"
#include "../Utilities/Validation.h"
#include <fstream>
#include <sstream>
#include <vector>

namespace HostelSystem {
    class FileManager {
        std::string fileName;
        static void writeStr(std::ofstream& out, const std::string& s) {
            size_t len = s.size(); out.write(reinterpret_cast<const char*>(&len), sizeof(len));
            if (len > 0) out.write(s.data(), static_cast<std::streamsize>(len));
        }
        static std::string readStr(std::ifstream& in) {
            size_t len = 0; in.read(reinterpret_cast<char*>(&len), sizeof(len));
            if (!in || len > 100000) throw HostelException("Corrupted binary string.");
            std::string s(len, '\0'); if (len > 0) in.read(&s[0], static_cast<std::streamsize>(len));
            if (!in) throw HostelException("Unexpected EOF."); return s;
        }
    public:
        explicit FileManager(const std::string& f = "students.txt") : fileName(f) {}
        void saveTextFile(const std::vector<Student>& list, const std::string& path) const {
            std::ofstream out(path); if (!out) throw HostelException("Cannot open " + path);
            for (const auto& s : list) out << s.id << "|" << s.name << "|" << s.phone << "|" << s.age << "|" << s.department << "|" << s.hostelPreference << "\n";
        }
        std::vector<Student> loadTextFile(const std::string& path) const {
            std::ifstream in(path); if (!in) { std::cout << "[Info] Missing " << path << ". Starting empty.\n"; return {}; }
            std::vector<Student> list; std::string line;
            try {
                while (std::getline(in, line)) {
                    if (Validation::isBlank(line)) continue;
                    std::stringstream ss(line); std::string id, n, p, a, d, pr;
                    if (!std::getline(ss, id, '|') || !std::getline(ss, n, '|') || !std::getline(ss, p, '|') ||
                        !std::getline(ss, a, '|') || !std::getline(ss, d, '|') || !std::getline(ss, pr))
                        throw HostelException("Malformed record: " + line);
                    list.emplace_back(id, n, p, std::stoi(a), d, pr);
                }
            } catch (const std::exception& ex) { throw HostelException(std::string("Load error: ") + ex.what()); }
            return list;
        }
        void appendTextFile(const Student& s, const std::string& path) const {
            std::ofstream out(path, std::ios::app); if (!out) throw HostelException("Cannot append " + path);
            out << s.id << "|" << s.name << "|" << s.phone << "|" << s.age << "|" << s.department << "|" << s.hostelPreference << "\n";
        }
        void saveBinaryFile(const std::vector<Student>& list, const std::string& path) const {
            std::ofstream out(path, std::ios::binary); if (!out) throw HostelException("Cannot open " + path);
            size_t count = list.size(); out.write(reinterpret_cast<const char*>(&count), sizeof(count));
            for (const auto& s : list) {
                writeStr(out, s.id); writeStr(out, s.name); writeStr(out, s.phone);
                out.write(reinterpret_cast<const char*>(&s.age), sizeof(s.age));
                writeStr(out, s.department); writeStr(out, s.hostelPreference);
            }
        }
        std::vector<Student> loadBinaryFile(const std::string& path) const {
            std::ifstream in(path, std::ios::binary); if (!in) { std::cout << "[Info] Missing " << path << ".\n"; return {}; }
            std::vector<Student> list;
            try {
                size_t count = 0; in.read(reinterpret_cast<char*>(&count), sizeof(count));
                if (!in || count > 100000) throw HostelException("Invalid binary count.");
                for (size_t i = 0; i < count; ++i) {
                    std::string id = readStr(in), n = readStr(in), p = readStr(in);
                    int age = 0; in.read(reinterpret_cast<char*>(&age), sizeof(age));
                    if (!in) throw HostelException("Failed reading age.");
                    std::string d = readStr(in), pr = readStr(in);
                    list.emplace_back(id, n, p, age, d, pr);
                }
            } catch (const std::exception&) { throw; }
            return list;
        }
    };
}
