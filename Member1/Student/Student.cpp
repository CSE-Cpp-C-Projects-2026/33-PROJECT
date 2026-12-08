#include "Student.h"
#include <iostream>

namespace HostelSystem {
    Student::Student(const std::string& id, const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref)
        : Person(id, name, phone), age(age), department(dept), hostelPreference(pref) {}

    void Student::registerStudent(const std::string& id, const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref) {
        this->id = id; this->name = name; this->phone = phone; this->age = age; this->department = dept; this->hostelPreference = pref;
    }
    void Student::updateStudent(const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref) {
        this->name = name; this->phone = phone; this->age = age; this->department = dept; this->hostelPreference = pref;
    }
    void Student::displayDetails() const {
        Person::displayDetails();
        std::cout << "Age: " << age << " | Dept: " << department << " | Pref: " << hostelPreference << "\n";
    }
    std::ostream& operator<<(std::ostream& os, const Student& s) {
        return os << "[" << s.id << "] " << s.name << " | Phone: " << s.phone << " | Age: " << s.age << " | Dept: " << s.department << " | Pref: " << s.hostelPreference;
    }
}
