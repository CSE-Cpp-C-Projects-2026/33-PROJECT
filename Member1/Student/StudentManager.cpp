#include "StudentManager.h"
#include "../Utilities/Validation.h"
#include <iostream>

namespace HostelSystem {

    bool StudentManager::existsById(const std::string& id) const {
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].getId() == id) {
                return true;
            }
        }
        return false;
    }

    void StudentManager::addStudent(const Student& student) {
        if (Validation::isBlank(student.getId()) ||
            Validation::isBlank(student.getName()) ||
            Validation::isBlank(student.getPhone()) ||
            Validation::isBlank(student.getDepartment())) {
            throw HostelException("Mandatory student fields (ID, Name, Phone, Department) cannot be blank.");
        }

        if (existsById(student.getId())) {
            throw HostelException("Duplicate student ID: " + student.getId());
        }

        students.push_back(student);
    }

    Student* StudentManager::findById(const std::string& id) {
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].getId() == id) {
                return &students[i];
            }
        }
        return nullptr;
    }

    const Student* StudentManager::findById(const std::string& id) const {
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].getId() == id) {
                return &students[i];
            }
        }
        return nullptr;
    }

    std::vector<Student> StudentManager::findByName(const std::string& nameQuery) const {
        std::vector<Student> matches;
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].getName().find(nameQuery) != std::string::npos) {
                matches.push_back(students[i]);
            }
        }
        return matches;
    }

    bool StudentManager::updateStudent(const std::string& id,
                                       const std::string& name,
                                       const std::string& phone,
                                       int age,
                                       const std::string& department,
                                       const std::string& hostelPreference) {
        Student* target = findById(id);
        if (target == nullptr) {
            return false;
        }
        target->updateStudent(name, phone, age, department, hostelPreference);
        return true;
    }

    void StudentManager::displayAllStudents() const {
        if (students.empty()) {
            std::cout << "No student records found.\n";
            return;
        }
        for (size_t i = 0; i < students.size(); ++i) {
            std::cout << "--- Student " << (i + 1) << " ---\n";
            students[i].displayDetails();
        }
    }

    void StudentManager::sortById() {
        // Full sorting options implemented in Block 2
    }

    void StudentManager::sortByName() {
        // Full sorting options implemented in Block 2
    }

    const std::vector<Student>& StudentManager::getStudents() const {
        return students;
    }

    void StudentManager::setStudents(const std::vector<Student>& newStudents) {
        students = newStudents;
    }

    size_t StudentManager::getCount() const {
        return students.size();
    }

    void StudentManager::clear() {
        students.clear();
    }

} // namespace HostelSystem
