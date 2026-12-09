#pragma once
#include "../Student/Student.h"
#include <string>
#include <vector>

namespace HostelSystem {
    // Handles text and field-wise binary persistence (matches Class Diagram)
    class FileManager {
    private:
        std::string fileName;
        static void writeStringBinary(std::ofstream& out, const std::string& str);
        static std::string readStringBinary(std::ifstream& in);
    public:
        FileManager() : fileName("students.txt") {}
        explicit FileManager(const std::string& defaultFile) : fileName(defaultFile) {}
        std::string getFileName() const { return fileName; }
        void setFileName(const std::string& name) { fileName = name; }
        void saveTextFile(const std::vector<Student>& students, const std::string& path) const;
        std::vector<Student> loadTextFile(const std::string& path) const;
        void appendTextFile(const Student& student, const std::string& path) const;
        void saveBinaryFile(const std::vector<Student>& students, const std::string& path) const;
        std::vector<Student> loadBinaryFile(const std::string& path) const;
    };
}
