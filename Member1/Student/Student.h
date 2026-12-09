#pragma once
#include "Person.h"
#include <iosfwd>
#include <string>

namespace HostelSystem {
    class FileManager;
    // Student class inheriting Person (matches Class Diagram)
    class Student : public Person {
    private:
        int age = 0;
        std::string department, hostelPreference;
    public:
        Student() = default;
        Student(const std::string& id, const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref);
        ~Student() override = default;
        void registerStudent(const std::string& id, const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref);
        void updateStudent(const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref);
        void displayDetails() const override;
        int getAge() const { return age; }
        std::string getDepartment() const { return department; }
        std::string getHostelPreference() const { return hostelPreference; }
        bool operator==(const Student& other) const { return this->id == other.id; }
        friend std::ostream& operator<<(std::ostream& os, const Student& s);
        friend class FileManager;
    };
}
