#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

// Abstract base class representing a person in the hostel system
class Person
{
protected:
    string personId;
    string name;
    string phone;
    static int totalPersonsCreated;

public:
    // Default constructor using initializer list
    Person() : personId(""), name(""), phone("")
    {
        totalPersonsCreated++;
    }

    // Parameterized constructor using initializer list
    Person(const string& id, const string& fullName, const string& contact)
        : personId(id), name(fullName), phone(contact)
    {
        totalPersonsCreated++;
    }

    // Copy constructor
    Person(const Person& other)
        : personId(other.personId), name(other.name), phone(other.phone)
    {
        totalPersonsCreated++;
    }

    Person& operator=(const Person& other) = default;

    // Virtual destructor for safe polymorphic deletion
    virtual ~Person()
    {
    }

    // Pure virtual function making Person an abstract class
    virtual void displayProfile() const = 0;

    // Virtual role descriptor for runtime polymorphism
    virtual string getRole() const
    {
        return "Person";
    }

    string getPersonId() const { return personId; }
    string getName() const { return name; }
    string getPhone() const { return phone; }

    void setName(const string& name)
    {
        this->name = name;
    }

    void setPhone(const string& phone)
    {
        this->phone = phone;
    }

    static int getTotalPersonsCreated()
    {
        return totalPersonsCreated;
    }
};

inline int Person::totalPersonsCreated = 0;

// Derived class representing hostel maintenance staff
class MaintenanceStaff : public Person
{
private:
    string specialty;
    bool available;

public:
    MaintenanceStaff()
        : Person(), specialty("General"), available(true)
    {
    }

    MaintenanceStaff(const string& id, const string& fullName,
                     const string& contact, const string& spec,
                     bool isAvail = true)
        : Person(id, fullName, contact), specialty(spec), available(isAvail)
    {
    }

    string getSpecialty() const { return specialty; }
    bool isAvailable() const { return available; }

    void setSpecialty(const string& spec) { this->specialty = spec; }
    void setAvailable(bool avail) { this->available = avail; }

    string getRole() const override
    {
        return "Maintenance Staff";
    }

    void displayProfile() const override
    {
        cout << "\n----- STAFF PROFILE -----\n";
        cout << "Staff ID: " << personId << endl;
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Specialty: " << specialty << endl;
        cout << "Status: " << (available ? "Available" : "Busy") << endl;
    }
};

#endif
