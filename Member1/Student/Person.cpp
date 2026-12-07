#include "Person.h"
#include <iostream>

namespace HostelSystem {

    int Person::personCount = 0;

    Person::Person()
        : id(""), name(""), phone("") {
        ++personCount;
    }

    Person::Person(const std::string& id, const std::string& name, const std::string& phone)
        : id(id), name(name), phone(phone) {
        ++personCount;
    }

    Person::Person(const Person& other)
        : id(other.id), name(other.name), phone(other.phone) {
        ++personCount;
    }

    Person::~Person() {
        if (personCount > 0) {
            --personCount;
        }
    }

    void Person::displayDetails() const {
        std::cout << "ID    : " << id << "\n"
                  << "Name  : " << name << "\n"
                  << "Phone : " << phone << "\n";
    }

    std::string Person::getId() const {
        return id;
    }

    std::string Person::getName() const {
        return name;
    }

    std::string Person::getPhone() const {
        return phone;
    }

    void Person::setId(const std::string& id) {
        this->id = id;
    }

    void Person::setName(const std::string& name) {
        this->name = name;
    }

    void Person::setPhone(const std::string& phone) {
        this->phone = phone;
    }

    int Person::getPersonCount() {
        return personCount;
    }

} // namespace HostelSystem
