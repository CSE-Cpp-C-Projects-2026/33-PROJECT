
#ifndef MAINTENANCE_H
#define MAINTENANCE_H

#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class Maintenance
{
private:
    string complaintId;
    string roomId;
    string studentId;
    string category;
    string description;
    string complaintDate;
    string priority;
    string status;

public:

    // Default constructor
    Maintenance()
    {
        complaintId = "";
        roomId = "";
        studentId = "";
        category = "";
        description = "";
        complaintDate = "";
        priority = "Normal";
        status = "Pending";
    }

    // Parameterized constructor
    Maintenance(string cId, string rId, string sId,
                string cat, string desc, string date,
                string pr, string st)
    {
        complaintId = cId;
        roomId = rId;
        studentId = sId;
        category = cat;
        description = desc;
        complaintDate = date;
        priority = pr;
        status = st;
    }

    // Exception-based validation
    void validate() const
    {
        if (complaintId.empty() || roomId.empty() ||
            studentId.empty() || category.empty() ||
            description.empty() || complaintDate.empty())
        {
            throw invalid_argument(
                "Required maintenance details cannot be empty."
            );
        }

        if (priority != "Low" &&
            priority != "Normal" &&
            priority != "High")
        {
            throw invalid_argument(
                "Invalid priority. Use Low, Normal or High."
            );
        }

        if (status != "Pending" &&
            status != "Assigned" &&
            status != "In Progress" &&
            status != "Completed")
        {
            throw invalid_argument(
                "Invalid maintenance status."
            );
        }
    }

    // Display complaint details
    void displayMaintenance() const
    {
        cout << "\n----- MAINTENANCE DETAILS -----\n";
        cout << "Complaint ID: " << complaintId << endl;
        cout << "Room ID: " << roomId << endl;
        cout << "Student ID: " << studentId << endl;
        cout << "Category: " << category << endl;
        cout << "Description: " << description << endl;
        cout << "Date: " << complaintDate << endl;
        cout << "Priority: " << priority << endl;
        cout << "Status: " << status << endl;
    }

    string getComplaintId() const
    {
        return complaintId;
    }

    string getRoomId() const
    {
        return roomId;
    }

    string getStatus() const
    {
        return status;
    }
};

#endif
