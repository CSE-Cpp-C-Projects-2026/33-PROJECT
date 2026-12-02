
#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
using namespace std;

class Student
{
private:
    // Student details
    string studentId;
    string name;
    string department;
    string phone;
    string address;
    int year;
    string guardianName;
    string guardianPhone;

public:

    // Default constructor
    Student()
    {
        studentId = "";
        name = "";
        department = "";
        phone = "";
        address = "";
        year = 0;
        guardianName = "";
        guardianPhone = "";
    }

    // Parameterized constructor
    Student(string id, string n, string dept,
            string ph, string addr, int yr,
            string gName, string gPhone)
    {
        studentId = id;
        name = n;
        department = dept;
        phone = ph;
        address = addr;
        year = yr;
        guardianName = gName;
        guardianPhone = gPhone;
    }

    // Display student details
    void displayStudent() const
    {
        cout << "\n----- STUDENT DETAILS -----\n";
        cout << "Student ID: " << studentId << endl;
        cout << "Name: " << name << endl;
        cout << "Department: " << department << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
        cout << "Year: " << year << endl;
        cout << "Guardian Name: " << guardianName << endl;
        cout << "Guardian Phone: " << guardianPhone << endl;
    }

    // Return student ID
    string getStudentId() const
    {
        return studentId;
    }

    // Update contact number
    void updatePhone(string newPhone)
    {
        phone = newPhone;
    }

    bool isValid() const
{
    if (studentId.empty() || name.empty())
    {
        return false;
    }

    if (year < 1 || year > 4)
    {
        return false;
    }

    if (phone.length() != 10)
    {
        return false;
    }

    return true;
}
};

#endif
