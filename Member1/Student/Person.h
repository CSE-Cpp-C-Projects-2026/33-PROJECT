#pragma once

#include <string>

namespace HostelSystem {

    // Base class matching the project Class Diagram
    // Demonstrates encapsulation, constructors, destructor, static member, and virtual dispatch
    class Person {
    protected:
        std::string id;
        std::string name;
        std::string phone;

    private:
        static int personCount;

    public:
        Person();
        Person(const std::string& id, const std::string& name, const std::string& phone);
        Person(const Person& other);
        virtual ~Person();

        // Polymorphic display method
        virtual void displayDetails() const;

        // Getters
        std::string getId() const;
        std::string getName() const;
        std::string getPhone() const;

        // Setters
        void setId(const std::string& id);
        void setName(const std::string& name);
        void setPhone(const std::string& phone);

        // Static member function
        static int getPersonCount();
    };

} // namespace HostelSystem
