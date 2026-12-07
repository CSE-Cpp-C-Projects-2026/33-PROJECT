#pragma once

#include "../Student/Student.h"
#include <string>
#include <vector>

namespace HostelSystem {

    // Handles text and binary file persistence (matches Class Diagram FileManager)
    class FileManager {
    private:
        std::string fileName;

    public:
        FileManager();
        explicit FileManager(const std::string& defaultFileName);

        std::string getFileName() const;
        void setFileName(const std::string& name);

        // Text file operations
        void saveTextFile(const std::vector<Student>& students, const std::string& path) const;
        std::vector<Student> loadTextFile(const std::string& path) const;
        void appendTextFile(const Student& student, const std::string& path) const;

        // Safe field-wise binary file operations (no raw std::string memory dumps)
        void saveBinaryFile(const std::vector<Student>& students, const std::string& path) const;
        std::vector<Student> loadBinaryFile(const std::string& path) const;
    };

} // namespace HostelSystem
