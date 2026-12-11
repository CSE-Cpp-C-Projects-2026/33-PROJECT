#ifndef FLOOR_H
#define FLOOR_H

#include <iostream>
#include <string>
using namespace std;

class Floor
{
private:
    string floorId;
    string hostelId;
    int floorNumber;
    string floorName;

public:
    Floor()
        : floorId(""), hostelId(""), floorNumber(0), floorName("")
    {
    }

    Floor(string fId, string hId, int fNumber, string fName)
        : floorId(fId), hostelId(hId), floorNumber(fNumber), floorName(fName)
    {
    }

    bool isValid() const
    {
        if (floorId.empty() || hostelId.empty() || floorName.empty())
            return false;
        if (floorNumber <= 0)
            return false;
        return true;
    }

    void displayFloor() const
    {
        cout << "\n----- FLOOR DETAILS -----\n";
        cout << "Floor ID: " << floorId << endl;
        cout << "Hostel ID: " << hostelId << endl;
        cout << "Floor Number: " << floorNumber << endl;
        cout << "Floor Name: " << floorName << endl;
    }

    string getFloorId() const { return floorId; }
    string getHostelId() const { return hostelId; }
    int getFloorNumber() const { return floorNumber; }
    string getFloorName() const { return floorName; }

    void setFloorNumber(int fNumber) { this->floorNumber = fNumber; }
    void setFloorName(const string& fName) { this->floorName = fName; }

    bool operator==(const Floor& other) const
    {
        return this->floorId == other.floorId;
    }
};

#endif
