#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
#include <cctype>
#include "Person.h"
using namespace std;

class Student : public Person
{
private:
    // Student-specific details (personId, name, phone inherited from Person)
    string department;
    string address;
    int year;
    string guardianName;
    string guardianPhone;

    static bool isTenDigitPhone(const string& ph)
    {
        if (ph.length() != 10)
            return false;
        for (char ch : ph)
        {
            if (!isdigit(static_cast<unsigned char>(ch)))
                return false;
        }
        return true;
    }

public:
    // Default constructor using initializer list
    Student()
        : Person(), department(""), address(""),
          year(0), guardianName(""), guardianPhone("")
    {
    }

    // Parameterized constructor using initializer list
    Student(string id, string n, string dept,
            string ph, string addr, int yr,
            string gName, string gPhone)
        : Person(id, n, ph), department(dept), address(addr),
          year(yr), guardianName(gName), guardianPhone(gPhone)
    {
    }

    // Copy constructor
    Student(const Student& other)
        : Person(other), department(other.department), address(other.address),
          year(other.year), guardianName(other.guardianName),
          guardianPhone(other.guardianPhone)
    {
    }

    Student& operator=(const Student& other) = default;

    // Display student details
    void displayStudent() const
    {
        cout << "\n----- STUDENT DETAILS -----\n";
        cout << "Student ID: " << personId << endl;
        cout << "Name: " << name << endl;
        cout << "Department: " << department << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
        cout << "Year: " << year << endl;
        cout << "Guardian Name: " << guardianName << endl;
        cout << "Guardian Phone: " << guardianPhone << endl;
    }

    // Polymorphic overrides from Person
    void displayProfile() const override
    {
        displayStudent();
    }

    string getRole() const override
    {
        return "Student";
    }

    // Getters
    string getStudentId() const { return personId; }
    string getDepartment() const { return department; }
    string getAddress() const { return address; }
    int getYear() const { return year; }
    string getGuardianName() const { return guardianName; }
    string getGuardianPhone() const { return guardianPhone; }

    // Setters using this pointer
    void setDepartment(const string& dept) { this->department = dept; }
    void setAddress(const string& addr) { this->address = addr; }
    void setYear(int yr) { this->year = yr; }
    void setGuardianName(const string& gName) { this->guardianName = gName; }
    void setGuardianPhone(const string& gPhone) { this->guardianPhone = gPhone; }

    // Update contact number
    void updatePhone(string newPhone)
    {
        this->phone = newPhone;
    }

    // Update editable student fields
    void updateDetails(const string& newName, const string& newDept,
                       const string& newPhone, const string& newAddr,
                       int newYear, const string& newGName,
                       const string& newGPhone)
    {
        this->name = newName;
        this->department = newDept;
        this->phone = newPhone;
        this->address = newAddr;
        this->year = newYear;
        this->guardianName = newGName;
        this->guardianPhone = newGPhone;
    }

    bool isValid() const
    {
        if (personId.empty() || name.empty() || department.empty() ||
            address.empty() || guardianName.empty())
        {
            return false;
        }

        if (year < 1 || year > 4)
        {
            return false;
        }

        if (!isTenDigitPhone(phone) || !isTenDigitPhone(guardianPhone))
        {
            return false;
        }

        return true;
    }

    bool operator==(const Student& other) const
    {
        return this->personId == other.personId;
    }
};

#endif
