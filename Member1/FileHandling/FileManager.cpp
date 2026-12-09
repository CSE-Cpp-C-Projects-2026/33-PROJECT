#include "FileManager.h"
#include "../Utilities/Validation.h"
#include <fstream>
#include <iostream>
#include <sstream>
namespace HostelSystem {
    void FileManager::writeStringBinary(std::ofstream& out, const std::string& str) {
        size_t len = str.size(); out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        if (len > 0) out.write(str.data(), static_cast<std::streamsize>(len));
    }
    std::string FileManager::readStringBinary(std::ifstream& in) {
        size_t len = 0; in.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (!in || len > 100000) throw HostelException("Corrupted binary string length.");
        std::string str(len, '\0');
        if (len > 0) in.read(&str[0], static_cast<std::streamsize>(len));
        if (!in) throw HostelException("Unexpected end of binary file.");
        return str;
    }
    void FileManager::saveTextFile(const std::vector<Student>& students, const std::string& path) const {
        std::ofstream out(path); if (!out) throw HostelException("Unable to open text file for writing: " + path);
        for (const auto& s : students) out << s.id << "|" << s.name << "|" << s.phone << "|" << s.age << "|" << s.department << "|" << s.hostelPreference << "\n";
        if (!out) throw HostelException("Failed while writing text file: " + path);
    }
    std::vector<Student> FileManager::loadTextFile(const std::string& path) const {
        std::ifstream in(path);
        if (!in) { std::cout << "[Info] Text file not found (" << path << "). Starting empty.\n"; return {}; }
        std::vector<Student> list; std::string line;
        try {
            while (std::getline(in, line)) {
                if (Validation::isBlank(line)) continue;
                std::stringstream ss(line); std::string id, name, phone, ageStr, dept, pref;
                if (!std::getline(ss, id, '|') || !std::getline(ss, name, '|') || !std::getline(ss, phone, '|') ||
                    !std::getline(ss, ageStr, '|') || !std::getline(ss, dept, '|') || !std::getline(ss, pref))
                    throw HostelException("Malformed record in text file: " + line);
                list.emplace_back(id, name, phone, std::stoi(ageStr), dept, pref);
            }
        } catch (const std::exception& ex) { throw HostelException(std::string("Text file load error: ") + ex.what()); }
        return list;
    }
    void FileManager::appendTextFile(const Student& s, const std::string& path) const {
        std::ofstream out(path, std::ios::app); if (!out) throw HostelException("Unable to open text file for append: " + path);
        out << s.id << "|" << s.name << "|" << s.phone << "|" << s.age << "|" << s.department << "|" << s.hostelPreference << "\n";
        if (!out) throw HostelException("Failed while appending to text file: " + path);
    }
    void FileManager::saveBinaryFile(const std::vector<Student>& students, const std::string& path) const {
        std::ofstream out(path, std::ios::binary); if (!out) throw HostelException("Unable to open binary file for writing: " + path);
        size_t count = students.size(); out.write(reinterpret_cast<const char*>(&count), sizeof(count));
        for (const auto& s : students) {
            writeStringBinary(out, s.id); writeStringBinary(out, s.name); writeStringBinary(out, s.phone);
            out.write(reinterpret_cast<const char*>(&s.age), sizeof(s.age));
            writeStringBinary(out, s.department); writeStringBinary(out, s.hostelPreference);
        }
        if (!out) throw HostelException("Failed while writing binary file: " + path);
    }
    std::vector<Student> FileManager::loadBinaryFile(const std::string& path) const {
        std::ifstream in(path, std::ios::binary);
        if (!in) { std::cout << "[Info] Binary file not found (" << path << "). Starting empty.\n"; return {}; }
        std::vector<Student> list;
        try {
            size_t count = 0; in.read(reinterpret_cast<char*>(&count), sizeof(count));
            if (!in || count > 100000) throw HostelException("Invalid record count in binary file.");
            for (size_t i = 0; i < count; ++i) {
                std::string id = readStringBinary(in), name = readStringBinary(in), phone = readStringBinary(in);
                int age = 0; in.read(reinterpret_cast<char*>(&age), sizeof(age));
                if (!in) throw HostelException("Failed reading student age from binary file.");
                std::string dept = readStringBinary(in), pref = readStringBinary(in);
                list.emplace_back(id, name, phone, age, dept, pref);
            }
        } catch (const std::exception&) { throw; }
        return list;
    }
}
