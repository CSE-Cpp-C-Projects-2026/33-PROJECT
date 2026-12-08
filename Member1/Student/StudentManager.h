#pragma once
#include "Student.h"
#include <string>
#include <vector>

namespace HostelSystem {
    using StudentComparator = bool (*)(const Student&, const Student&); // Function pointer for sorting

    class StudentManager {
    private:
        std::vector<Student> students;
        const Student* findByIdRecursive(const std::string& id, size_t index) const;
    public:
        void validateStudentFields(const Student& s) const;
        bool existsById(const std::string& id) const;
        void addStudent(const Student& s);
        Student* findById(const std::string& id);
        const Student* findById(const std::string& id) const;
        std::vector<Student> findByName(const std::string& nameQuery) const;
        bool updateStudent(const std::string& id, const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref);
        void displayAllStudents() const;
        void sortBy(StudentComparator cmp);
        void sortById();
        void sortByName();
        int countByDepartment(const std::string& dept) const;
        const std::vector<Student>& getStudents() const { return students; }
        void setStudents(const std::vector<Student>& list) { students = list; }
        size_t getCount() const { return students.size(); }
    };
}
