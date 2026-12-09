#ifndef ALLOCATION_H
#define ALLOCATION_H

#include <iostream>
#include <string>
using namespace std;

class Allocation
{
private:
    string allocationId;
    string studentId;
    string roomId;
    string allocationDate;
    string checkInDate;
    string checkOutDate;
    string status;

public:
    // Default constructor
    Allocation()
        : allocationId(""), studentId(""), roomId(""),
          allocationDate(""), checkInDate(""), checkOutDate(""),
          status("Pending")
    {
    }

    // Parameterized constructor
    Allocation(string aId, string sId, string rId,
               string aDate, string inDate,
               string outDate, string allocationStatus)
        : allocationId(aId), studentId(sId), roomId(rId),
          allocationDate(aDate), checkInDate(inDate),
          checkOutDate(outDate), status(allocationStatus)
    {
    }

    // Validate allocation details
    bool isValid() const
    {
        if (allocationId.empty() ||
            studentId.empty() ||
            roomId.empty() ||
            allocationDate.empty())
        {
            return false;
        }

        if (status != "Pending" &&
            status != "Active" &&
            status != "Completed" &&
            status != "Cancelled")
        {
            return false;
        }

        if (status == "Active" && checkInDate.empty())
        {
            return false;
        }

        if (status == "Completed" &&
            (checkInDate.empty() || checkOutDate.empty()))
        {
            return false;
        }

        return true;
    }

    // Display allocation details
    void displayAllocation() const
    {
        cout << "\n----- ALLOCATION DETAILS -----\n";
        cout << "Allocation ID: " << allocationId << endl;
        cout << "Student ID: " << studentId << endl;
        cout << "Room ID: " << roomId << endl;
        cout << "Allocation Date: " << allocationDate << endl;
        cout << "Check-in Date: " << checkInDate << endl;
        cout << "Check-out Date: " << checkOutDate << endl;
        cout << "Status: " << status << endl;
    }

    // Getters
    string getAllocationId() const { return allocationId; }
    string getStudentId() const { return studentId; }
    string getRoomId() const { return roomId; }
    string getAllocationDate() const { return allocationDate; }
    string getCheckInDate() const { return checkInDate; }
    string getCheckOutDate() const { return checkOutDate; }
    string getStatus() const { return status; }

    // Setters and state helpers
    void setCheckInDate(const string& date) { this->checkInDate = date; }
    void setCheckOutDate(const string& date) { this->checkOutDate = date; }
    void setStatus(const string& newStatus) { this->status = newStatus; }

    void checkIn(const string& date)
    {
        this->checkInDate = date;
        this->status = "Active";
    }

    void checkOut(const string& date)
    {
        this->checkOutDate = date;
        this->status = "Completed";
    }

    void cancel()
    {
        this->status = "Cancelled";
    }

    bool operator==(const Allocation& other) const
    {
        return this->allocationId == other.allocationId;
    }
};

#endif
