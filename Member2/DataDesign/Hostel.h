#ifndef HOSTEL_H
#define HOSTEL_H

#include <iostream>
#include <string>
using namespace std;

class Hostel
{
private:
    string hostelId;
    string hostelName;
    string blockName;
    string address;
    int totalFloors;

public:
    // Default constructor
    Hostel()
        : hostelId(""), hostelName(""), blockName(""),
          address(""), totalFloors(0)
    {
    }

    // Parameterized constructor
    Hostel(string id, string name, string block,
           string addr, int floors)
        : hostelId(id), hostelName(name), blockName(block),
          address(addr), totalFloors(floors)
    {
    }

    // Validate hostel details
    bool isValid() const
    {
        if (hostelId.empty() ||
            hostelName.empty() ||
            blockName.empty() ||
            address.empty())
        {
            return false;
        }

        if (totalFloors <= 0)
        {
            return false;
        }

        return true;
    }

    // Display hostel details
    void displayHostel() const
    {
        cout << "\n----- HOSTEL DETAILS -----\n";
        cout << "Hostel ID: " << hostelId << endl;
        cout << "Hostel Name: " << hostelName << endl;
        cout << "Block: " << blockName << endl;
        cout << "Address: " << address << endl;
        cout << "Total Floors: " << totalFloors << endl;
    }

    // Getters
    string getHostelId() const { return hostelId; }
    string getHostelName() const { return hostelName; }
    string getBlockName() const { return blockName; }
    string getAddress() const { return address; }
    int getTotalFloors() const { return totalFloors; }

    // Setters
    void setHostelName(const string& name) { this->hostelName = name; }
    void setBlockName(const string& block) { this->blockName = block; }
    void setAddress(const string& addr) { this->address = addr; }
    void setTotalFloors(int floors) { this->totalFloors = floors; }

    bool operator==(const Hostel& other) const
    {
        return this->hostelId == other.hostelId;
    }
};

#endif
