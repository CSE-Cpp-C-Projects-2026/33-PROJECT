#pragma once

#include "Student.h"
#include <vector>
#include <string>

namespace HostelSystem {

    // Manages the collection of Student records and validation rules
    class StudentManager {
    private:
        std::vector<Student> students;

    public:
        StudentManager() = default;

        // Checks whether a student ID already exists
        bool existsById(const std::string& id) const;

        // Registers a new student after validating mandatory fields and uniqueness
        void addStudent(const Student& student);

        // Searches for a student by exact ID (returns pointer or nullptr)
        Student* findById(const std::string& id);
        const Student* findById(const std::string& id) const;

        // Searches for students whose name contains the given text (case-insensitive)
        std::vector<Student> findByName(const std::string& nameQuery) const;

        // Updates an existing student's editable fields
        bool updateStudent(const std::string& id,
                           const std::string& name,
                           const std::string& phone,
                           int age,
                           const std::string& department,
                           const std::string& hostelPreference);

        // Displays all student records
        void displayAllStudents() const;

        // Sorting helpers
        void sortById();
        void sortByName();

        // Data accessors for persistence and integration
        const std::vector<Student>& getStudents() const;
        void setStudents(const std::vector<Student>& newStudents);
        size_t getCount() const;
        void clear();
    };

} // namespace HostelSystem
