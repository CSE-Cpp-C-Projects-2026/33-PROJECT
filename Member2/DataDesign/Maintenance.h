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

    // Extended tracking fields
    string assignedStaff;
    string actionNotes;
    string completionDate;
    double materialCost;

public:
    // Default constructor
    Maintenance()
        : complaintId(""), roomId(""), studentId(""),
          category(""), description(""), complaintDate(""),
          priority("Normal"), status("Pending"),
          assignedStaff(""), actionNotes(""), completionDate(""),
          materialCost(0.0)
    {
    }

    // Parameterized constructor (preserving original 8-arg signature via defaults)
    Maintenance(string cId, string rId, string sId,
                string cat, string desc, string date,
                string pr, string st,
                string staff = "", string notes = "",
                string compDate = "", double cost = 0.0)
        : complaintId(cId), roomId(rId), studentId(sId),
          category(cat), description(desc), complaintDate(date),
          priority(pr), status(st),
          assignedStaff(staff), actionNotes(notes),
          completionDate(compDate), materialCost(cost)
    {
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

        if (materialCost < 0.0)
        {
            throw invalid_argument(
                "Material cost cannot be negative."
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
        if (!assignedStaff.empty())
            cout << "Assigned Staff: " << assignedStaff << endl;
        if (!actionNotes.empty())
            cout << "Action Notes: " << actionNotes << endl;
        if (!completionDate.empty())
            cout << "Completion Date: " << completionDate << endl;
        if (materialCost > 0.0)
            cout << "Material Cost: Rs." << materialCost << endl;
    }

    // Getters
    string getComplaintId() const { return complaintId; }
    string getRoomId() const { return roomId; }
    string getStudentId() const { return studentId; }
    string getCategory() const { return category; }
    string getDescription() const { return description; }
    string getComplaintDate() const { return complaintDate; }
    string getPriority() const { return priority; }
    string getStatus() const { return status; }
    string getAssignedStaff() const { return assignedStaff; }
    string getActionNotes() const { return actionNotes; }
    string getCompletionDate() const { return completionDate; }
    double getMaterialCost() const { return materialCost; }

    int getPriorityRank() const
    {
        if (priority == "High") return 3;
        if (priority == "Normal") return 2;
        return 1;
    }

    // Setters / workflow helpers
    void setStatus(const string& newStatus) { this->status = newStatus; }
    void setAssignedStaff(const string& staff) { this->assignedStaff = staff; }
    void setActionNotes(const string& notes) { this->actionNotes = notes; }
    void setCompletionDate(const string& date) { this->completionDate = date; }
    void setMaterialCost(double cost) { this->materialCost = cost; }

    void assignStaff(const string& staff, const string& notes = "")
    {
        this->assignedStaff = staff;
        if (!notes.empty())
            this->actionNotes = notes;
        this->status = "Assigned";
    }

    bool operator==(const Maintenance& other) const
    {
        return this->complaintId == other.complaintId;
    }
};

#endif
