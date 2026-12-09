#pragma once
#include "Student.h"
#include "../Utilities/Validation.h"
#include <algorithm>
#include <vector>

namespace HostelSystem {
    using StudentComparator = bool (*)(const Student&, const Student&);
    class StudentManager {
        std::vector<Student> students;
        const Student* findByIdRec(const std::string& id, size_t idx) const {
            if (idx >= students.size()) return nullptr;
            return (students[idx].getId() == id) ? &students[idx] : findByIdRec(id, idx + 1);
        }
        static std::string lower(std::string s) {
            for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            return s;
        }
    public:
        void validate(const Student& s) const {
            if (Validation::isBlank(s.getId()) || Validation::isBlank(s.getName()) || Validation::isBlank(s.getPhone()) || Validation::isBlank(s.getDepartment()))
                throw HostelException("Mandatory fields cannot be blank.");
            if (Validation::containsDelimiter(s.getId()) || Validation::containsDelimiter(s.getName()) || Validation::containsDelimiter(s.getDepartment()))
                throw HostelException("Fields cannot contain '|'.");
            if (!Validation::isValidPhone(s.getPhone())) throw HostelException("Invalid phone (7-15 digits).");
            if (!Validation::isValidAge(s.getAge())) throw HostelException("Invalid age (15-100).");
        }
        void addStudent(const Student& s) {
            validate(s);
            if (findByIdRec(s.getId(), 0)) throw HostelException("Duplicate student ID: " + s.getId());
            students.push_back(s);
        }
        Student* findById(const std::string& id) {
            auto it = std::find_if(students.begin(), students.end(), [&](const Student& s) { return s.getId() == id; });
            return it != students.end() ? &(*it) : nullptr;
        }
        const Student* findById(const std::string& id) const { return findByIdRec(id, 0); }
        std::vector<Student> findByName(const std::string& q) const {
            std::vector<Student> out; std::string n = lower(Validation::trim(q));
            for (const auto& s : students) if (!n.empty() && lower(s.getName()).find(n) != std::string::npos) out.push_back(s);
            return out;
        }
        bool updateStudent(const std::string& id, const std::string& n, const std::string& p, int a, const std::string& d, const std::string& pr) {
            Student* t = findById(id); if (!t) return false;
            Student u(id, n, p, a, d, pr); validate(u); t->updateStudent(n, p, a, d, pr); return true;
        }
        void displayAll() const {
            if (students.empty()) { std::cout << "No student records.\n"; return; }
            for (size_t i = 0; i < students.size(); ++i) std::cout << (i + 1) << ". " << students[i] << "\n";
        }
        void sortBy(StudentComparator cmp) { if (cmp) std::sort(students.begin(), students.end(), cmp); }
        void sortById() { sortBy([](const Student& a, const Student& b) { return a.getId() < b.getId(); }); }
        void sortByName() { sortBy([](const Student& a, const Student& b) { return lower(a.getName()) < lower(b.getName()); }); }
        const std::vector<Student>& getStudents() const { return students; }
        void setStudents(const std::vector<Student>& l) { students = l; }
        size_t getCount() const { return students.size(); }
    };
}
