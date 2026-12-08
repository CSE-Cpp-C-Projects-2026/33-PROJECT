#ifndef ROOM_H
#define ROOM_H

#include <iostream>
#include <string>
using namespace std;

class Room
{
private:
    string roomId;
    string hostelId;
    int floorNumber;
    int roomNumber;
    string roomType;
    int capacity;
    string facilities;
    string status;

public:
    // Default constructor
    Room()
        : roomId(""), hostelId(""), floorNumber(0), roomNumber(0),
          roomType(""), capacity(0), facilities(""), status("Available")
    {
    }

    // Parameterized constructor
    Room(string rId, string hId, int floor,
         int number, string type, int cap,
         string facility, string roomStatus)
        : roomId(rId), hostelId(hId), floorNumber(floor), roomNumber(number),
          roomType(type), capacity(cap), facilities(facility), status(roomStatus)
    {
    }

    // Validate room details
    bool isValid() const
    {
        if (roomId.empty() || hostelId.empty() ||
            roomType.empty() || facilities.empty())
        {
            return false;
        }

        if (floorNumber <= 0 || roomNumber <= 0 ||
            capacity <= 0)
        {
            return false;
        }

        if (status != "Available" &&
            status != "Occupied" &&
            status != "Maintenance")
        {
            return false;
        }

        return true;
    }

    // Display room details
    void displayRoom() const
    {
        cout << "\n----- ROOM DETAILS -----\n";
        cout << "Room ID: " << roomId << endl;
        cout << "Hostel ID: " << hostelId << endl;
        cout << "Floor: " << floorNumber << endl;
        cout << "Room Number: " << roomNumber << endl;
        cout << "Room Type: " << roomType << endl;
        cout << "Capacity: " << capacity << endl;
        cout << "Facilities: " << facilities << endl;
        cout << "Status: " << status << endl;
    }

    // Getters
    string getRoomId() const { return roomId; }
    string getHostelId() const { return hostelId; }
    int getFloorNumber() const { return floorNumber; }
    int getRoomNumber() const { return roomNumber; }
    string getRoomType() const { return roomType; }
    int getCapacity() const { return capacity; }
    string getFacilities() const { return facilities; }
    string getStatus() const { return status; }

    // Setters
    void setStatus(const string& newStatus) { this->status = newStatus; }
    void setFacilities(const string& newFacilities) { this->facilities = newFacilities; }
    void setCapacity(int newCapacity) { this->capacity = newCapacity; }
    void setRoomType(const string& newType) { this->roomType = newType; }

    // Operator overloading for sorting and comparison
    bool operator<(const Room& other) const
    {
        return this->roomId < other.roomId;
    }

    bool operator==(const Room& other) const
    {
        return this->roomId == other.roomId;
    }
};

#endif
