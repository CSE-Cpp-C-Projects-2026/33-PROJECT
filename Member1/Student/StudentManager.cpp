#include "StudentManager.h"
#include "../Utilities/Validation.h"
#include <algorithm>
#include <cctype>
#include <iostream>

namespace HostelSystem {
    static std::string toLowerCopy(std::string s) {
        for (char& ch : s) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        return s;
    }
    const Student* StudentManager::findByIdRecursive(const std::string& id, size_t index) const {
        if (index >= students.size()) return nullptr;
        return (students[index].getId() == id) ? &students[index] : findByIdRecursive(id, index + 1);
    }
    void StudentManager::validateStudentFields(const Student& s) const {
        if (Validation::isBlank(s.getId()) || Validation::isBlank(s.getName()) ||
            Validation::isBlank(s.getPhone()) || Validation::isBlank(s.getDepartment()))
            throw HostelException("Mandatory fields (ID, Name, Phone, Department) cannot be blank.");
        if (Validation::containsDelimiter(s.getId()) || Validation::containsDelimiter(s.getName()) ||
            Validation::containsDelimiter(s.getDepartment()) || Validation::containsDelimiter(s.getHostelPreference()))
            throw HostelException("Fields cannot contain the '|' character.");
        if (!Validation::isValidPhone(s.getPhone())) throw HostelException("Invalid phone number (7-15 digits).");
        if (!Validation::isValidAge(s.getAge())) throw HostelException("Invalid age (must be between 15 and 100).");
    }
    bool StudentManager::existsById(const std::string& id) const { return findByIdRecursive(id, 0) != nullptr; }
    void StudentManager::addStudent(const Student& s) {
        validateStudentFields(s);
        if (existsById(s.getId())) throw HostelException("Duplicate student ID: " + s.getId());
        students.push_back(s);
    }
    Student* StudentManager::findById(const std::string& id) {
        auto it = std::find_if(students.begin(), students.end(), [&](const Student& s) { return s.getId() == id; });
        return (it != students.end()) ? &(*it) : nullptr;
    }
    const Student* StudentManager::findById(const std::string& id) const { return findByIdRecursive(id, 0); }
    std::vector<Student> StudentManager::findByName(const std::string& nameQuery) const {
        std::vector<Student> matches;
        std::string needle = toLowerCopy(Validation::trim(nameQuery));
        if (needle.empty()) return matches;
        for (const auto& s : students) if (toLowerCopy(s.getName()).find(needle) != std::string::npos) matches.push_back(s);
        return matches;
    }
    bool StudentManager::updateStudent(const std::string& id, const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref) {
        Student* target = findById(id);
        if (!target) return false;
        Student updated(id, name, phone, age, dept, pref);
        validateStudentFields(updated);
        target->updateStudent(name, phone, age, dept, pref);
        return true;
    }
    void StudentManager::displayAllStudents() const {
        if (students.empty()) { std::cout << "No student records found.\n"; return; }
        for (size_t i = 0; i < students.size(); ++i) std::cout << (i + 1) << ". " << students[i] << "\n";
    }
    void StudentManager::sortBy(StudentComparator cmp) { if (cmp) std::sort(students.begin(), students.end(), cmp); }
    void StudentManager::sortById() { sortBy([](const Student& a, const Student& b) { return a.getId() < b.getId(); }); }
    void StudentManager::sortByName() { sortBy([](const Student& a, const Student& b) { return toLowerCopy(a.getName()) < toLowerCopy(b.getName()); }); }
    int StudentManager::countByDepartment(const std::string& dept) const {
        std::string target = toLowerCopy(Validation::trim(dept));
        return static_cast<int>(std::count_if(students.begin(), students.end(), [&](const Student& s) { return toLowerCopy(s.getDepartment()) == target; }));
    }
}
