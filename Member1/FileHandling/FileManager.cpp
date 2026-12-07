#include "FileManager.h"
#include "../Utilities/Validation.h"

namespace HostelSystem {

    FileManager::FileManager() : fileName("students.txt") {}

    FileManager::FileManager(const std::string& defaultFileName)
        : fileName(defaultFileName) {}

    std::string FileManager::getFileName() const {
        return fileName;
    }

    void FileManager::setFileName(const std::string& name) {
        fileName = name;
    }

    void FileManager::saveTextFile(const std::vector<Student>& students, const std::string& path) const {
        (void)students;
        (void)path;
        // Full text file writing implemented in Block 3
    }

    std::vector<Student> FileManager::loadTextFile(const std::string& path) const {
        (void)path;
        // Full text file reading implemented in Block 3
        return {};
    }

    void FileManager::appendTextFile(const Student& student, const std::string& path) const {
        (void)student;
        (void)path;
        // Full text file append implemented in Block 3
    }

    void FileManager::saveBinaryFile(const std::vector<Student>& students, const std::string& path) const {
        (void)students;
        (void)path;
        // Full field-wise binary serialization implemented in Block 3
    }

    std::vector<Student> FileManager::loadBinaryFile(const std::string& path) const {
        (void)path;
        // Full field-wise binary deserialization implemented in Block 3
        return {};
    }

} // namespace HostelSystem
