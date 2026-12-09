#pragma once
#include <iostream>
#include <string>

namespace HostelSystem {
    class FileManager;
    class Person {
    protected:
        std::string id, name, phone;
        static inline int personCount = 0;
    public:
        Person() { ++personCount; }
        Person(const std::string& id, const std::string& name, const std::string& phone) : id(id), name(name), phone(phone) { ++personCount; }
        virtual ~Person() { if (personCount > 0) --personCount; }
        virtual void displayDetails() const { std::cout << "ID: " << id << " | Name: " << name << " | Phone: " << phone << "\n"; }
        std::string getId() const { return id; }
        std::string getName() const { return name; }
        std::string getPhone() const { return phone; }
        static int getPersonCount() { return personCount; }
    };

    class Student : public Person {
        int age = 0;
        std::string department, hostelPreference;
    public:
        Student() = default;
        Student(const std::string& id, const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref)
            : Person(id, name, phone), age(age), department(dept), hostelPreference(pref) {}
        void updateStudent(const std::string& n, const std::string& p, int a, const std::string& d, const std::string& pr) {
            name = n; phone = p; age = a; department = d; hostelPreference = pr;
        }
        void displayDetails() const override {
            Person::displayDetails();
            std::cout << "Age: " << age << " | Dept: " << department << " | Pref: " << hostelPreference << "\n";
        }
        int getAge() const { return age; }
        std::string getDepartment() const { return department; }
        std::string getHostelPreference() const { return hostelPreference; }
        bool operator==(const Student& o) const { return id == o.id; }
        friend std::ostream& operator<<(std::ostream& os, const Student& s) {
            return os << "[" << s.id << "] " << s.name << " | Phone: " << s.phone << " | Age: " << s.age << " | Dept: " << s.department << " | Pref: " << s.hostelPreference;
        }
        friend class FileManager;
    };
}
