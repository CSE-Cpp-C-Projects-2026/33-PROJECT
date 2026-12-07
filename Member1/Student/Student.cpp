#include "Student.h"
#include <iostream>

namespace HostelSystem {

    Student::Student()
        : Person(), age(0), department(""), hostelPreference("") {
    }

    Student::Student(const std::string& id,
                     const std::string& name,
                     const std::string& phone,
                     int age,
                     const std::string& department,
                     const std::string& hostelPreference)
        : Person(id, name, phone),
          age(age),
          department(department),
          hostelPreference(hostelPreference) {
    }

    Student::Student(const Student& other)
        : Person(other),
          age(other.age),
          department(other.department),
          hostelPreference(other.hostelPreference) {
    }

    Student::~Student() = default;

    void Student::registerStudent(const std::string& id,
                                  const std::string& name,
                                  const std::string& phone,
                                  int age,
                                  const std::string& department,
                                  const std::string& hostelPreference) {
        this->id = id;
        this->name = name;
        this->phone = phone;
        this->age = age;
        this->department = department;
        this->hostelPreference = hostelPreference;
    }

    void Student::updateStudent(const std::string& name,
                                const std::string& phone,
                                int age,
                                const std::string& department,
                                const std::string& hostelPreference) {
        this->name = name;
        this->phone = phone;
        this->age = age;
        this->department = department;
        this->hostelPreference = hostelPreference;
    }

    void Student::displayDetails() const {
        Person::displayDetails();
        std::cout << "Age               : " << age << "\n"
                  << "Department        : " << department << "\n"
                  << "Hostel Preference : " << hostelPreference << "\n";
    }

    int Student::getAge() const {
        return age;
    }

    std::string Student::getDepartment() const {
        return department;
    }

    std::string Student::getHostelPreference() const {
        return hostelPreference;
    }

    void Student::setAge(int age) {
        this->age = age;
    }

    void Student::setDepartment(const std::string& department) {
        this->department = department;
    }

    void Student::setHostelPreference(const std::string& hostelPreference) {
        this->hostelPreference = hostelPreference;
    }

    bool Student::operator==(const Student& other) const {
        return this->id == other.id;
    }

    std::ostream& operator<<(std::ostream& os, const Student& student) {
        os << "[" << student.id << "] " << student.name
           << " | Phone: " << student.phone
           << " | Age: " << student.age
           << " | Dept: " << student.department
           << " | Pref: " << student.hostelPreference;
        return os;
    }

} // namespace HostelSystem
