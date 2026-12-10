#pragma once
#include "Student.h"
#include "../Utilities/Validation.h"
#include <algorithm>
#include <vector>

namespace HostelSystem {
    using SortFn = bool (*)(const Student&, const Student&);
    class StudentManager {
        std::vector<Student> student_list;
        const Student* search_rec(const std::string& id, size_t idx) const {
            if (idx >= student_list.size()) return nullptr;
            return (student_list[idx].get_id() == id) ? &student_list[idx] : search_rec(id, idx + 1);
        }
    public:
        void check_student(const Student& s) const {
            if (is_blank(s.get_id()) || is_blank(s.get_name()) || is_blank(s.get_phone()) || is_blank(s.get_department()))
                throw HostelException("Mandatory fields cannot be blank.");
            if (has_pipe(s.get_id()) || has_pipe(s.get_name()) || has_pipe(s.get_department()))
                throw HostelException("Fields cannot contain '|'.");
            if (!is_valid_phone(s.get_phone())) throw HostelException("Invalid phone number.");
            if (!is_valid_age(s.get_age())) throw HostelException("Invalid age (15-100).");
        }
        void add_student(const Student& s) {
            check_student(s);
            if (search_rec(s.get_id(), 0)) throw HostelException("Duplicate student ID: " + s.get_id());
            student_list.push_back(s);
        }
        Student* find_by_id(const std::string& id) {
            auto it = std::find_if(student_list.begin(), student_list.end(), [&](const Student& s) { return s.get_id() == id; });
            return it != student_list.end() ? &(*it) : nullptr;
        }
        const Student* find_by_id(const std::string& id) const { return search_rec(id, 0); }
        bool update_student(const std::string& id, const std::string& n, const std::string& p, int a, const std::string& d, const std::string& pr) {
            Student* t = find_by_id(id); if (!t) return false;
            Student u(id, n, p, a, d, pr); check_student(u); t->update_info(n, p, a, d, pr); return true;
        }
        void show_all() const {
            if (student_list.empty()) { std::cout << "No student records.\n"; return; }
            for (size_t i = 0; i < student_list.size(); ++i) std::cout << (i + 1) << ". " << student_list[i] << "\n";
        }
        void sort_students(SortFn cmp) { if (cmp) std::sort(student_list.begin(), student_list.end(), cmp); }
        const std::vector<Student>& get_list() const { return student_list; }
        void set_list(const std::vector<Student>& l) { student_list = l; }
        size_t get_count() const { return student_list.size(); }
    };
}
