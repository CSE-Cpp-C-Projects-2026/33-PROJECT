#pragma once

#include "Person.h"
#include <iosfwd>
#include <string>

namespace HostelSystem {

    class FileManager; // Forward declaration to avoid circular dependency

    // Student class inheriting from Person (matches Class Diagram)
    class Student : public Person {
    private:
        int age;
        std::string department;
        std::string hostelPreference;

    public:
        Student();
        Student(const std::string& id,
                const std::string& name,
                const std::string& phone,
                int age,
                const std::string& department,
                const std::string& hostelPreference);
        Student(const Student& other);
        ~Student() override;

        // Core Class Diagram operations
        void registerStudent(const std::string& id,
                             const std::string& name,
                             const std::string& phone,
                             int age,
                             const std::string& department,
                             const std::string& hostelPreference);

        void updateStudent(const std::string& name,
                           const std::string& phone,
                           int age,
                           const std::string& department,
                           const std::string& hostelPreference);

        void displayDetails() const override;

        // Getters
        int getAge() const;
        std::string getDepartment() const;
        std::string getHostelPreference() const;

        // Setters
        void setAge(int age);
        void setDepartment(const std::string& department);
        void setHostelPreference(const std::string& hostelPreference);

        // Operator overloading: compare students by unique ID
        bool operator==(const Student& other) const;

        // Friend function for stream output
        friend std::ostream& operator<<(std::ostream& os, const Student& student);

        // Friend class for controlled file serialization access
        friend class FileManager;
    };

} // namespace HostelSystem
