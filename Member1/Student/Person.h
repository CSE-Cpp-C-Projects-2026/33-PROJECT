#pragma once
#include <iostream>
#include <string>

namespace HostelSystem {
    // Base class matching the project Class Diagram
    class Person {
    protected:
        std::string id, name, phone;
        static inline int personCount = 0;
    public:
        Person() { ++personCount; }
        Person(const std::string& id, const std::string& name, const std::string& phone) : id(id), name(name), phone(phone) { ++personCount; }
        Person(const Person& other) : id(other.id), name(other.name), phone(other.phone) { ++personCount; }
        virtual ~Person() { if (personCount > 0) --personCount; }
        virtual void displayDetails() const { std::cout << "ID: " << id << " | Name: " << name << " | Phone: " << phone << "\n"; }
        std::string getId() const { return id; }
        std::string getName() const { return name; }
        std::string getPhone() const { return phone; }
        static int getPersonCount() { return personCount; }
    };
}
