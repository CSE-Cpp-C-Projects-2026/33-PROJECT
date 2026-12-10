#pragma once
#include <iostream>
#include <string>

namespace HostelSystem {
    class FileManager;
    class Person {
    protected:
        std::string person_id, full_name, phone_number;
        static inline int total_people = 0;
    public:
        Person() { ++total_people; }
        Person(const std::string& id, const std::string& name, const std::string& phone) : person_id(id), full_name(name), phone_number(phone) { ++total_people; }
        virtual ~Person() { if (total_people > 0) --total_people; }
        virtual void show_details() const { std::cout << "ID: " << person_id << " | Name: " << full_name << " | Phone: " << phone_number << "\n"; }
        std::string get_id() const { return person_id; }
        std::string get_name() const { return full_name; }
        std::string get_phone() const { return phone_number; }
    };

    class Student : public Person {
        int student_age = 0;
        std::string department_name, hostel_choice;
    public:
        Student() = default;
        Student(const std::string& id, const std::string& name, const std::string& phone, int age, const std::string& dept, const std::string& pref)
            : Person(id, name, phone), student_age(age), department_name(dept), hostel_choice(pref) {}
        void update_info(const std::string& n, const std::string& p, int a, const std::string& d, const std::string& pr) {
            full_name = n; phone_number = p; student_age = a; department_name = d; hostel_choice = pr;
        }
        void show_details() const override {
            Person::show_details();
            std::cout << "Age: " << student_age << " | Dept: " << department_name << " | Pref: " << hostel_choice << "\n";
        }
        int get_age() const { return student_age; }
        std::string get_department() const { return department_name; }
        std::string get_preference() const { return hostel_choice; }
        bool operator==(const Student& o) const { return person_id == o.person_id; }
        friend std::ostream& operator<<(std::ostream& os, const Student& s) {
            return os << "[" << s.person_id << "] " << s.full_name << " | Phone: " << s.phone_number << " | Age: " << s.student_age << " | Dept: " << s.department_name;
        }
        friend class FileManager;
    };
}
