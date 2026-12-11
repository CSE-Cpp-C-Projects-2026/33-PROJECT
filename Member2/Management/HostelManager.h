#ifndef HOSTEL_MANAGER_H
#define HOSTEL_MANAGER_H

#include <iostream>
#include <iomanip>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <stdexcept>

#include "../DataDesign/Person.h"
#include "../DataDesign/Student.h"
#include "../DataDesign/Hostel.h"
#include "../DataDesign/Floor.h"
#include "../DataDesign/Room.h"
#include "../DataDesign/Allocation.h"
#include "../DataDesign/Fee.h"
#include "../DataDesign/Payment.h"
#include "../DataDesign/Maintenance.h"
#include "HostelUtils.h"

using namespace std;

// Function pointer typedefs for maintenance filtering and fee computation
typedef bool (*MaintenanceFilterFn)(const Maintenance&);
typedef double (*FeeFormulaFn)(double, double);

// Predicate functions usable via function pointers
inline bool isHighPriorityComplaint(const Maintenance& m)
{
    return m.getPriority() == "High";
}

inline bool isOpenComplaint(const Maintenance& m)
{
    return m.getStatus() != "Completed";
}

inline bool isCompletedComplaint(const Maintenance& m)
{
    return m.getStatus() == "Completed";
}

inline double standardPayableFormula(double amount, double concession)
{
    return amount - concession;
}

inline double lateFeePayableFormula(double amount, double concession)
{
    const double LATE_SURCHARGE = 250.0;
    return (amount - concession) + LATE_SURCHARGE;
}

class HostelManager
{
private:
    vector<Student> students;
    vector<Hostel> hostels;
    vector<Floor> floors;
    vector<Room> rooms;
    vector<Allocation> allocations;
    vector<Fee> fees;
    vector<Payment> payments;
    vector<Maintenance> complaints;
    vector<MaintenanceStaff> staffList;

    // Additional STL containers with distinct roles
    set<string> registeredStudentIds;
    set<string> registeredRoomIds;
    queue<string> pendingMaintenanceQueue;
    stack<string> recentActionStack;
    list<string> activityLog;
    map<string, double> studentBalanceMap;

    static int totalOperations;

    // Internal helper: sync room status ("Available" / "Occupied") with active allocations
    void syncRoomAvailability(const string& roomId)
    {
        Room* room = findRoomById(roomId);
        if (room == nullptr || room->getStatus() == "Maintenance")
            return;

        int occupied = getOccupiedBedCount(roomId);
        if (occupied >= room->getCapacity())
            room->setStatus("Occupied");
        else
            room->setStatus("Available");
    }

    // Internal helper: recompute student's total outstanding balance in map
    void refreshStudentBalance(const string& studentId)
    {
        double total = 0.0;
        for (const auto& f : fees)
        {
            if (f.getStudentId() == studentId)
                total += calculateOutstandingBalance(f.getFeeId());
        }
        studentBalanceMap[studentId] = total;
    }

    void recordAction(const string& summary)
    {
        totalOperations++;
        recentActionStack.push(summary);
        activityLog.push_back(summary);
    }

    // Recursive helper implementations
    void recursiveDisplayStudentsHelper(size_t index) const
    {
        if (index >= students.size())
            return;
        students[index].displayStudent();
        recursiveDisplayStudentsHelper(index + 1);
    }

    int recursiveCountPendingMaintenanceHelper(size_t index) const
    {
        if (index >= complaints.size())
            return 0;
        int add = (complaints[index].getStatus() != "Completed") ? 1 : 0;
        return add + recursiveCountPendingMaintenanceHelper(index + 1);
    }

public:
    HostelManager()
    {
        // Default maintenance staff available for assignment
        staffList.push_back(MaintenanceStaff("STF01", "Kumar", "9876500001", "Electrical", true));
        staffList.push_back(MaintenanceStaff("STF02", "Suresh", "9876500002", "Plumbing", true));
        staffList.push_back(MaintenanceStaff("STF03", "Mani", "9876500003", "General", true));
    }

    static int getTotalOperations() { return totalOperations; }

    // ================= LOOKUP HELPERS (POINTERS & CALL BY REFERENCE) =================

    template <typename T, typename Getter>
    static T* findById(vector<T>& items, const string& id, Getter getId)
    {
        auto it = find_if(items.begin(), items.end(),
            [&id, &getId](const T& item) { return getId(item) == id; });
        return (it != items.end()) ? &(*it) : nullptr;
    }

    template <typename T, typename Getter>
    static const T* findById(const vector<T>& items, const string& id, Getter getId)
    {
        auto it = find_if(items.begin(), items.end(),
            [&id, &getId](const T& item) { return getId(item) == id; });
        return (it != items.end()) ? &(*it) : nullptr;
    }

    template <typename T, typename PrintFn>
    static void printFoundOrMissing(const T* item, const string& missingMsg, PrintFn printFn)
    {
        if (item == nullptr)
            cout << missingMsg << "\n";
        else
            printFn(*item);
    }

    template <typename T, typename PrintFn>
    static void printAllOrEmpty(const vector<T>& items, const string& emptyMsg, PrintFn printFn)
    {
        if (items.empty())
        {
            cout << emptyMsg << "\n";
            return;
        }
        for (typename vector<T>::const_iterator it = items.begin(); it != items.end(); ++it)
            printFn(*it);
    }

    Student* findStudentById(const string& id)
    {
        return findById(students, id, [](const Student& s) { return s.getStudentId(); });
    }

    const Student* findStudentById(const string& id) const
    {
        return findById(students, id, [](const Student& s) { return s.getStudentId(); });
    }

    bool tryGetStudent(const string& id, Student& outStudent) const
    {
        const Student* found = findStudentById(id);
        if (found == nullptr)
            return false;
        outStudent = *found;
        return true;
    }

    Hostel* findHostelById(const string& id)
    {
        return findById(hostels, id, [](const Hostel& h) { return h.getHostelId(); });
    }

    const Hostel* findHostelById(const string& id) const
    {
        return findById(hostels, id, [](const Hostel& h) { return h.getHostelId(); });
    }

    Floor* findFloorById(const string& id)
    {
        return findById(floors, id, [](const Floor& f) { return f.getFloorId(); });
    }

    const Floor* findFloorById(const string& id) const
    {
        return findById(floors, id, [](const Floor& f) { return f.getFloorId(); });
    }

    const Floor* findFloorByHostelAndNumber(const string& hostelId, int floorNumber) const
    {
        for (const auto& f : floors)
        {
            if (f.getHostelId() == hostelId && f.getFloorNumber() == floorNumber)
                return &f;
        }
        return nullptr;
    }

    Room* findRoomById(const string& id)
    {
        return findById(rooms, id, [](const Room& r) { return r.getRoomId(); });
    }

    const Room* findRoomById(const string& id) const
    {
        return findById(rooms, id, [](const Room& r) { return r.getRoomId(); });
    }

    Allocation* findAllocationById(const string& id)
    {
        return findById(allocations, id, [](const Allocation& a) { return a.getAllocationId(); });
    }

    const Allocation* findAllocationById(const string& id) const
    {
        return findById(allocations, id, [](const Allocation& a) { return a.getAllocationId(); });
    }

    Fee* findFeeById(const string& id)
    {
        return findById(fees, id, [](const Fee& f) { return f.getFeeId(); });
    }

    const Fee* findFeeById(const string& id) const
    {
        return findById(fees, id, [](const Fee& f) { return f.getFeeId(); });
    }

    Payment* findPaymentById(const string& id)
    {
        return findById(payments, id, [](const Payment& p) { return p.getPaymentId(); });
    }

    const Payment* findPaymentById(const string& id) const
    {
        return findById(payments, id, [](const Payment& p) { return p.getPaymentId(); });
    }

    Maintenance* findMaintenanceById(const string& id)
    {
        return findById(complaints, id, [](const Maintenance& m) { return m.getComplaintId(); });
    }

    const Maintenance* findMaintenanceById(const string& id) const
    {
        return findById(complaints, id, [](const Maintenance& m) { return m.getComplaintId(); });
    }

    int getOccupiedBedCount(const string& roomId) const
    {
        return static_cast<int>(count_if(
            allocations.begin(), allocations.end(),
            [&roomId](const Allocation& a)
            {
                return a.getRoomId() == roomId && a.getStatus() == "Active";
            }));
    }

    // ================= STUDENT MANAGEMENT =================

    bool checkDuplicateStudentId(const string& id) const
    {
        return registeredStudentIds.find(id) != registeredStudentIds.end() ||
               findStudentById(id) != nullptr;
    }

    void addStudent(const Student& student)
    {
        if (!student.isValid())
            throw invalid_argument("Invalid student details. Check mandatory fields, year (1-4), and 10-digit phone numbers.");

        if (checkDuplicateStudentId(student.getStudentId()))
            throw invalid_argument("Student ID already exists.");

        students.push_back(student);
        registeredStudentIds.insert(student.getStudentId());
        studentBalanceMap[student.getStudentId()] = 0.0;
        recordAction("Added student " + student.getStudentId());
        cout << "Student registered successfully.\n";
    }

    void updateStudent(const string& id, const string& newName, const string& newDept,
                       const string& newPhone, const string& newAddr, int newYear,
                       const string& newGName, const string& newGPhone)
    {
        Student* s = findStudentById(id);
        if (s == nullptr)
            throw invalid_argument("Student ID not found.");

        Student candidate(id, newName, newDept, newPhone, newAddr, newYear, newGName, newGPhone);
        if (!candidate.isValid())
            throw invalid_argument("Updated student details are invalid.");

        s->updateDetails(newName, newDept, newPhone, newAddr, newYear, newGName, newGPhone);
        recordAction("Updated student " + id);
        cout << "Student updated successfully.\n";
    }

    void searchStudent(const string& id) const
    {
        printFoundOrMissing(findStudentById(id), "Student not found.",
            [](const Student& s) { s.displayStudent(); });
    }

    void displayAllStudents() const
    {
        printAllOrEmpty(students, "No students registered.",
            [](const Student& s) { s.displayStudent(); });
    }

    // Recursive display of students
    void recursiveDisplayStudents() const
    {
        if (students.empty())
        {
            cout << "No students registered.\n";
            return;
        }
        cout << "\n----- STUDENT LIST (RECURSIVE TRAVERSAL) -----\n";
        recursiveDisplayStudentsHelper(0);
    }

    // ================= HOSTEL MANAGEMENT =================

    bool checkDuplicateHostelId(const string& id) const
    {
        return findHostelById(id) != nullptr;
    }

    void addHostel(const Hostel& hostel)
    {
        if (!hostel.isValid())
            throw invalid_argument("Invalid hostel details. Mandatory fields and positive floor count are required.");

        if (checkDuplicateHostelId(hostel.getHostelId()))
            throw invalid_argument("Hostel ID already exists.");

        hostels.push_back(hostel);
        recordAction("Added hostel " + hostel.getHostelId());
        cout << "Hostel registered successfully.\n";
    }

    void searchHostel(const string& id) const
    {
        printFoundOrMissing(findHostelById(id), "Hostel not found.",
            [](const Hostel& h) { h.displayHostel(); });
    }

    void displayAllHostels() const
    {
        printAllOrEmpty(hostels, "No hostels registered.",
            [](const Hostel& h) { h.displayHostel(); });
    }

    void updateHostel(const string& id, const string& newName, const string& newBlock,
                      const string& newAddress, int newTotalFloors)
    {
        Hostel* h = findHostelById(id);
        if (h == nullptr)
            throw invalid_argument("Hostel ID does not exist.");

        if (newName.empty() || newBlock.empty() || newAddress.empty() || newTotalFloors <= 0)
            throw invalid_argument("Invalid hostel details. Mandatory fields and positive floor count are required.");

        for (const auto& f : floors)
        {
            if (f.getHostelId() == id && f.getFloorNumber() > newTotalFloors)
                throw invalid_argument("Total floors cannot be less than an existing registered floor number.");
        }
        for (const auto& r : rooms)
        {
            if (r.getHostelId() == id && r.getFloorNumber() > newTotalFloors)
                throw invalid_argument("Total floors cannot be less than an existing room's floor number.");
        }

        h->setHostelName(newName);
        h->setBlockName(newBlock);
        h->setAddress(newAddress);
        h->setTotalFloors(newTotalFloors);
        recordAction("Updated hostel " + id);
        cout << "Hostel updated successfully.\n";
    }

    void deleteHostel(const string& id)
    {
        Hostel* h = findHostelById(id);
        if (h == nullptr)
            throw invalid_argument("Hostel ID does not exist.");

        for (const auto& f : floors)
        {
            if (f.getHostelId() == id)
                throw invalid_argument("Cannot delete hostel while floors exist under it.");
        }
        for (const auto& r : rooms)
        {
            if (r.getHostelId() == id)
                throw invalid_argument("Cannot delete hostel while rooms exist under it.");
        }

        hostels.erase(remove_if(hostels.begin(), hostels.end(),
            [&id](const Hostel& item) { return item.getHostelId() == id; }), hostels.end());
        recordAction("Deleted hostel " + id);
        cout << "Hostel deleted successfully.\n";
    }

    // ================= FLOOR MANAGEMENT =================

    void addFloor(const Floor& floorObj)
    {
        if (!floorObj.isValid())
            throw invalid_argument("Invalid floor details. Mandatory fields and positive floor number are required.");

        const Hostel* hostel = findHostelById(floorObj.getHostelId());
        if (hostel == nullptr)
            throw invalid_argument("Referenced Hostel ID does not exist.");

        if (floorObj.getFloorNumber() > hostel->getTotalFloors())
            throw invalid_argument("Floor number exceeds hostel's total floors.");

        if (findFloorById(floorObj.getFloorId()) != nullptr)
            throw invalid_argument("Floor ID already exists.");

        if (findFloorByHostelAndNumber(floorObj.getHostelId(), floorObj.getFloorNumber()) != nullptr)
            throw invalid_argument("Floor number already exists for this hostel.");

        floors.push_back(floorObj);
        recordAction("Added floor " + floorObj.getFloorId());
        cout << "Floor registered successfully.\n";
    }

    void searchFloor(const string& id) const
    {
        printFoundOrMissing(findFloorById(id), "Floor not found.",
            [](const Floor& f) { f.displayFloor(); });
    }

    void displayAllFloors() const
    {
        printAllOrEmpty(floors, "No floors registered.",
            [](const Floor& f) { f.displayFloor(); });
    }

    void updateFloor(const string& id, int newFloorNumber, const string& newFloorName)
    {
        Floor* f = findFloorById(id);
        if (f == nullptr)
            throw invalid_argument("Floor ID does not exist.");

        if (newFloorNumber <= 0 || newFloorName.empty())
            throw invalid_argument("Invalid floor details.");

        const Hostel* hostel = findHostelById(f->getHostelId());
        if (hostel != nullptr && newFloorNumber > hostel->getTotalFloors())
            throw invalid_argument("Floor number exceeds hostel's total floors.");

        for (const auto& other : floors)
        {
            if (other.getFloorId() != id && other.getHostelId() == f->getHostelId() &&
                other.getFloorNumber() == newFloorNumber)
                throw invalid_argument("Floor number already exists for this hostel.");
        }

        if (newFloorNumber != f->getFloorNumber())
        {
            for (const auto& r : rooms)
            {
                if (r.getHostelId() == f->getHostelId() && r.getFloorNumber() == f->getFloorNumber())
                    throw invalid_argument("Cannot change floor number while rooms exist on this floor.");
            }
        }

        f->setFloorNumber(newFloorNumber);
        f->setFloorName(newFloorName);
        recordAction("Updated floor " + id);
        cout << "Floor updated successfully.\n";
    }

    void deleteFloor(const string& id)
    {
        Floor* f = findFloorById(id);
        if (f == nullptr)
            throw invalid_argument("Floor ID does not exist.");

        for (const auto& r : rooms)
        {
            if (r.getHostelId() == f->getHostelId() && r.getFloorNumber() == f->getFloorNumber())
                throw invalid_argument("Cannot delete floor while rooms exist on it.");
        }

        floors.erase(remove_if(floors.begin(), floors.end(),
            [&id](const Floor& item) { return item.getFloorId() == id; }), floors.end());
        recordAction("Deleted floor " + id);
        cout << "Floor deleted successfully.\n";
    }

    // ================= ROOM MANAGEMENT =================

    void addRoom(const Room& room)
    {
        if (!room.isValid())
            throw invalid_argument("Invalid room details.");

        const Hostel* hostel = findHostelById(room.getHostelId());
        if (hostel == nullptr)
            throw invalid_argument("Hostel ID does not exist.");

        if (room.getFloorNumber() > hostel->getTotalFloors())
            throw invalid_argument("Floor number exceeds hostel's total floors.");

        bool hasRegisteredFloors = false;
        for (const auto& f : floors)
        {
            if (f.getHostelId() == room.getHostelId())
            {
                hasRegisteredFloors = true;
                break;
            }
        }
        if (hasRegisteredFloors &&
            findFloorByHostelAndNumber(room.getHostelId(), room.getFloorNumber()) == nullptr)
            throw invalid_argument("Floor number is not registered for this hostel.");

        if (registeredRoomIds.find(room.getRoomId()) != registeredRoomIds.end() ||
            findRoomById(room.getRoomId()) != nullptr)
            throw invalid_argument("Room ID already exists.");

        if (room.getStatus() == "Occupied")
            throw invalid_argument("New room cannot be created as Occupied without active allocations.");

        rooms.push_back(room);
        registeredRoomIds.insert(room.getRoomId());
        recordAction("Added room " + room.getRoomId());
        cout << "Room registered successfully.\n";
    }

    void searchRoom(const string& id) const
    {
        printFoundOrMissing(findRoomById(id), "Room not found.",
            [](const Room& r) { r.displayRoom(); });
    }

    void displayAllRooms() const
    {
        printAllOrEmpty(rooms, "No rooms registered.",
            [](const Room& r) { r.displayRoom(); });
    }

    void updateRoomStatus(const string& roomId, const string& newStatus)
    {
        Room* r = findRoomById(roomId);
        if (r == nullptr)
            throw invalid_argument("Room ID does not exist.");

        if (newStatus != "Available" && newStatus != "Occupied" && newStatus != "Maintenance")
            throw invalid_argument("Invalid room status. Use Available, Occupied, or Maintenance.");

        int occupied = getOccupiedBedCount(roomId);

        if (newStatus == "Maintenance" && occupied > 0)
            throw invalid_argument("Cannot mark room as Maintenance while active students occupy it.");

        if (newStatus == "Available" && occupied >= r->getCapacity())
            throw invalid_argument("Cannot mark a full room as Available.");

        if (newStatus == "Occupied" && occupied == 0)
            throw invalid_argument("Cannot mark an empty room as Occupied without active allocations.");

        r->setStatus(newStatus);
        recordAction("Updated room " + roomId + " status to " + newStatus);
        cout << "Room status updated successfully.\n";
    }

    void updateRoom(const string& roomId, const string& newType, int newCapacity,
                    const string& newFacilities, const string& newStatus)
    {
        Room* r = findRoomById(roomId);
        if (r == nullptr)
            throw invalid_argument("Room ID does not exist.");

        if (newType.empty() || newFacilities.empty() || newCapacity <= 0)
            throw invalid_argument("Invalid room details.");

        if (newStatus != "Available" && newStatus != "Occupied" && newStatus != "Maintenance")
            throw invalid_argument("Invalid room status. Use Available, Occupied, or Maintenance.");

        int occupied = getOccupiedBedCount(roomId);
        if (newCapacity < occupied)
            throw invalid_argument("New capacity cannot be less than currently occupied beds.");
        if (newStatus == "Maintenance" && occupied > 0)
            throw invalid_argument("Cannot mark room as Maintenance while active students occupy it.");
        if (newStatus == "Available" && occupied >= newCapacity)
            throw invalid_argument("Cannot mark a full room as Available.");
        if (newStatus == "Occupied" && occupied == 0)
            throw invalid_argument("Cannot mark an empty room as Occupied without active allocations.");

        r->setRoomType(newType);
        r->setCapacity(newCapacity);
        r->setFacilities(newFacilities);
        r->setStatus(newStatus);
        recordAction("Updated room " + roomId);
        cout << "Room updated successfully.\n";
    }

    void deleteRoom(const string& roomId)
    {
        Room* r = findRoomById(roomId);
        if (r == nullptr)
            throw invalid_argument("Room ID does not exist.");

        for (const auto& a : allocations)
        {
            if (a.getRoomId() == roomId && (a.getStatus() == "Pending" || a.getStatus() == "Active"))
                throw invalid_argument("Cannot delete room with Pending or Active allocations.");
        }
        for (const auto& c : complaints)
        {
            if (c.getRoomId() == roomId && c.getStatus() != "Completed")
                throw invalid_argument("Cannot delete room with open maintenance complaints.");
        }

        rooms.erase(remove_if(rooms.begin(), rooms.end(),
            [&roomId](const Room& item) { return item.getRoomId() == roomId; }), rooms.end());
        registeredRoomIds.erase(roomId);
        recordAction("Deleted room " + roomId);
        cout << "Room deleted successfully.\n";
    }

    // ================= ALLOCATION MANAGEMENT =================

    void addAllocation(const Allocation& allocation)
    {
        if (!allocation.isValid())
            throw invalid_argument("Invalid allocation details.");

        if (!isValidDate(allocation.getAllocationDate()))
            throw invalid_argument("Invalid allocation date. Expected YYYY-MM-DD.");

        if (!allocation.getCheckInDate().empty())
        {
            if (!isValidDate(allocation.getCheckInDate()) ||
                allocation.getCheckInDate() < allocation.getAllocationDate())
                throw invalid_argument("Invalid check-in date.");
        }

        if (!allocation.getCheckOutDate().empty())
        {
            if (!isValidDate(allocation.getCheckOutDate()) ||
                allocation.getCheckOutDate() < allocation.getCheckInDate())
                throw invalid_argument("Invalid check-out date.");
        }

        if (findStudentById(allocation.getStudentId()) == nullptr)
            throw invalid_argument("Student does not exist.");

        const Room* room = findRoomById(allocation.getRoomId());
        if (room == nullptr)
            throw invalid_argument("Room does not exist.");

        if (findAllocationById(allocation.getAllocationId()) != nullptr)
            throw invalid_argument("Allocation ID already exists.");

        if (allocation.getStatus() == "Active" || allocation.getStatus() == "Pending")
        {
            if (room->getStatus() == "Maintenance")
                throw invalid_argument("Cannot allocate a room under Maintenance.");

            for (const auto& a : allocations)
            {
                if (a.getStudentId() == allocation.getStudentId() &&
                    (a.getStatus() == "Active" || a.getStatus() == "Pending"))
                    throw invalid_argument("Student already has an Active or Pending allocation.");
            }

            int occupiedCount = getOccupiedBedCount(allocation.getRoomId());
            if (occupiedCount >= room->getCapacity())
                throw invalid_argument("Room capacity exceeded.");
        }

        allocations.push_back(allocation);
        syncRoomAvailability(allocation.getRoomId());
        recordAction("Added allocation " + allocation.getAllocationId());
        cout << "Allocation recorded successfully.\n";
    }

    void checkInStudent(const string& allocationId, const string& checkInDate)
    {
        Allocation* alloc = findAllocationById(allocationId);
        if (alloc == nullptr)
            throw invalid_argument("Allocation ID does not exist.");

        if (alloc->getStatus() != "Pending")
            throw invalid_argument("Invalid transition: Only Pending allocations can be checked in.");

        if (!isValidDate(checkInDate) || checkInDate < alloc->getAllocationDate())
            throw invalid_argument("Invalid check-in date (must be YYYY-MM-DD and >= allocation date).");

        const Room* room = findRoomById(alloc->getRoomId());
        if (room == nullptr)
            throw invalid_argument("Referenced room no longer exists.");

        if (room->getStatus() == "Maintenance")
            throw invalid_argument("Cannot check in: Room is currently under Maintenance.");

        for (const auto& a : allocations)
        {
            if (a.getAllocationId() != allocationId &&
                a.getStudentId() == alloc->getStudentId() &&
                a.getStatus() == "Active")
                throw invalid_argument("Student already has another Active allocation.");
        }

        if (getOccupiedBedCount(alloc->getRoomId()) >= room->getCapacity())
            throw invalid_argument("Room capacity exceeded at check-in.");

        alloc->checkIn(checkInDate);
        syncRoomAvailability(alloc->getRoomId());
        recordAction("Checked in allocation " + allocationId);
        cout << "Student checked in successfully.\n";
    }

    void checkOutStudent(const string& allocationId, const string& checkOutDate)
    {
        Allocation* alloc = findAllocationById(allocationId);
        if (alloc == nullptr)
            throw invalid_argument("Allocation ID does not exist.");

        if (alloc->getStatus() != "Active")
            throw invalid_argument("Invalid transition: Only Active allocations can be checked out.");

        if (!isValidDate(checkOutDate) || checkOutDate < alloc->getCheckInDate())
            throw invalid_argument("Invalid check-out date (must be YYYY-MM-DD and >= check-in date).");

        alloc->checkOut(checkOutDate);
        syncRoomAvailability(alloc->getRoomId());
        recordAction("Checked out allocation " + allocationId);
        cout << "Student checked out successfully.\n";
    }

    void cancelAllocation(const string& allocationId)
    {
        Allocation* alloc = findAllocationById(allocationId);
        if (alloc == nullptr)
            throw invalid_argument("Allocation ID does not exist.");

        if (alloc->getStatus() != "Pending")
            throw invalid_argument("Only Pending allocations can be cancelled.");

        alloc->cancel();
        recordAction("Cancelled allocation " + allocationId);
        cout << "Allocation cancelled successfully.\n";
    }

    void transferStudent(const string& studentId, const string& newRoomId,
                         const string& transferDate, const string& newAllocationId)
    {
        if (findStudentById(studentId) == nullptr)
            throw invalid_argument("Student ID does not exist.");

        const Room* targetRoom = findRoomById(newRoomId);
        if (targetRoom == nullptr)
            throw invalid_argument("Target Room ID does not exist.");

        if (targetRoom->getStatus() == "Maintenance")
            throw invalid_argument("Cannot transfer to a room under Maintenance.");

        if (!isValidDate(transferDate))
            throw invalid_argument("Invalid transfer date.");

        if (findAllocationById(newAllocationId) != nullptr)
            throw invalid_argument("New Allocation ID already exists.");

        Allocation* currentActive = nullptr;
        for (auto& a : allocations)
        {
            if (a.getStudentId() == studentId && a.getStatus() == "Active")
            {
                currentActive = &a;
                break;
            }
        }

        if (currentActive == nullptr)
            throw invalid_argument("Student does not have an Active allocation to transfer.");

        if (currentActive->getRoomId() == newRoomId)
            throw invalid_argument("Student is already allocated to this room.");

        if (transferDate < currentActive->getCheckInDate())
            throw invalid_argument("Transfer date cannot precede current check-in date.");

        if (getOccupiedBedCount(newRoomId) >= targetRoom->getCapacity())
            throw invalid_argument("Target room capacity is full.");

        string oldRoomId = currentActive->getRoomId();
        currentActive->checkOut(transferDate);

        Allocation newAlloc(newAllocationId, studentId, newRoomId,
                            transferDate, transferDate, "", "Active");
        allocations.push_back(newAlloc);

        syncRoomAvailability(oldRoomId);
        syncRoomAvailability(newRoomId);
        recordAction("Transferred " + studentId + " from " + oldRoomId + " to " + newRoomId);
        cout << "Student transferred successfully. Allocation history preserved.\n";
    }

    void searchAllocation(const string& id) const
    {
        printFoundOrMissing(findAllocationById(id), "Allocation not found.",
            [](const Allocation& a) { a.displayAllocation(); });
    }

    void displayAllAllocations() const
    {
        printAllOrEmpty(allocations, "No allocations recorded.",
            [](const Allocation& a) { a.displayAllocation(); });
    }

    // ================= FEE MANAGEMENT =================

    void addFee(const Fee& fee)
    {
        if (!fee.isValid())
            throw invalid_argument("Invalid fee details.");

        if (!isValidDate(fee.getDueDate()))
            throw invalid_argument("Invalid due date. Expected YYYY-MM-DD.");

        if (findStudentById(fee.getStudentId()) == nullptr)
            throw invalid_argument("Student does not exist.");

        if (findFeeById(fee.getFeeId()) != nullptr)
            throw invalid_argument("Fee ID already exists.");

        fees.push_back(fee);
        refreshStudentBalance(fee.getStudentId());
        recordAction("Added fee " + fee.getFeeId());
        cout << "Fee added successfully.\n";
    }

    void searchFee(const string& id) const
    {
        const Fee* f = findFeeById(id);
        if (f == nullptr)
            cout << "Fee record not found.\n";
        else
        {
            f->displayFee();
            cout << "Outstanding Balance: Rs." << calculateOutstandingBalance(id) << endl;
        }
    }

    // Default argument demonstration: optionally show only fees with dues
    void displayFees(bool onlyWithDues = false) const
    {
        if (fees.empty())
        {
            cout << "No fee records found.\n";
            return;
        }

        int printed = 0;
        for (const auto& f : fees)
        {
            double balance = calculateOutstandingBalance(f.getFeeId());
            if (onlyWithDues && balance <= 0.0)
                continue;

            f.displayFee();
            cout << "Outstanding Balance: Rs." << balance << endl;
            printed++;
        }

        if (printed == 0)
            cout << "No fee records match the selected filter.\n";
    }

    // Function overloading: by feeId OR by amount/concession with optional formula pointer
    double calculatePayableAmount(const string& feeId) const
    {
        const Fee* f = findFeeById(feeId);
        if (f == nullptr)
            throw invalid_argument("Fee ID does not exist.");
        return f->calculatePayable();
    }

    double calculatePayableAmount(double amount, double concession,
                                  FeeFormulaFn formula = standardPayableFormula) const
    {
        if (amount <= 0.0 || concession < 0.0 || concession > amount)
            throw invalid_argument("Invalid fee amount or concession.");
        return formula(amount, concession);
    }

    // ================= PAYMENT MANAGEMENT =================

    double calculateOutstandingBalance(const string& feeId) const
    {
        const Fee* fee = findFeeById(feeId);
        if (fee == nullptr)
            throw invalid_argument("Fee ID does not exist.");

        double payable = fee->calculatePayable();
        double completedPaid = 0.0;

        for (const auto& p : payments)
        {
            if (p.getFeeId() == feeId && p.getStatus() == "Completed")
                completedPaid += p.getAmountPaid();
        }

        double balance = payable - completedPaid;
        return (balance < 0.0) ? 0.0 : balance;
    }

    double calculateStudentTotalOutstanding(const string& studentId) const
    {
        double total = 0.0;
        for (const auto& f : fees)
        {
            if (f.getStudentId() == studentId)
                total += calculateOutstandingBalance(f.getFeeId());
        }
        return total;
    }

    void addPayment(const Payment& payment)
    {
        if (!payment.isValid())
            throw invalid_argument("Invalid payment details.");

        if (!isValidDate(payment.getPaymentDate()))
            throw invalid_argument("Invalid payment date. Expected YYYY-MM-DD.");

        const Fee* fee = findFeeById(payment.getFeeId());
        if (fee == nullptr)
            throw invalid_argument("Fee ID does not exist.");

        if (fee->getStudentId() != payment.getStudentId())
            throw invalid_argument("Payment student ID does not match the referenced fee's student ID.");

        if (findPaymentById(payment.getPaymentId()) != nullptr)
            throw invalid_argument("Payment ID already exists.");

        double outstanding = calculateOutstandingBalance(payment.getFeeId());
        if (payment.getStatus() != "Failed")
        {
            if (outstanding <= 0.0)
                throw invalid_argument("Fee is already fully paid. Duplicate payment rejected.");

            if (payment.getAmountPaid() > outstanding)
                throw invalid_argument("Payment amount exceeds remaining outstanding balance.");
        }

        payments.push_back(payment);
        refreshStudentBalance(payment.getStudentId());
        recordAction("Recorded payment " + payment.getPaymentId());
        cout << "Payment recorded successfully.\n";

        if (payment.getStatus() == "Completed")
            generateReceipt(payment.getPaymentId());
    }

    void cancelPendingPayment(const string& paymentId)
    {
        Payment* p = findPaymentById(paymentId);
        if (p == nullptr)
            throw invalid_argument("Payment ID does not exist.");

        if (p->getStatus() != "Pending")
            throw invalid_argument("Only Pending payments can be cancelled.");

        p->setStatus("Failed");
        refreshStudentBalance(p->getStudentId());
        recordAction("Cancelled pending payment " + paymentId);
        cout << "Pending payment cancelled.\n";
    }

    void displayPaymentHistory(const string& studentId = "") const
    {
        if (payments.empty())
        {
            cout << "No payment records found.\n";
            return;
        }

        int countShown = 0;
        for (const auto& p : payments)
        {
            if (!studentId.empty() && p.getStudentId() != studentId)
                continue;
            p.displayPayment();
            countShown++;
        }

        if (countShown == 0)
            cout << "No matching payments found.\n";
    }

    ReceiptData generateReceipt(const string& paymentId) const
    {
        const Payment* p = findPaymentById(paymentId);
        if (p == nullptr)
            throw invalid_argument("Payment ID does not exist.");

        ReceiptData receipt;
        receipt.paymentId = p->getPaymentId();
        receipt.feeId = p->getFeeId();
        receipt.studentId = p->getStudentId();
        receipt.paymentDate = p->getPaymentDate();
        receipt.amountPaid = p->getAmountPaid();
        receipt.paymentMethod = p->getPaymentMethod();
        receipt.status = p->getStatus();
        receipt.remainingBalance = calculateOutstandingBalance(p->getFeeId());

        cout << "\n========== PAYMENT RECEIPT ==========\n";
        cout << "Receipt / Payment ID : " << receipt.paymentId << endl;
        cout << "Fee ID               : " << receipt.feeId << endl;
        cout << "Student ID           : " << receipt.studentId << endl;
        cout << "Payment Date         : " << receipt.paymentDate << endl;
        cout << "Payment Method       : " << receipt.paymentMethod << endl;
        cout << "Status               : " << receipt.status << endl;
        cout << "Amount Paid          : Rs." << receipt.amountPaid << endl;
        cout << "Remaining Balance    : Rs." << receipt.remainingBalance << endl;
        cout << "=====================================\n";

        return receipt;
    }

    // ================= MAINTENANCE MANAGEMENT =================

    void addMaintenance(const Maintenance& complaint)
    {
        // Exception handling with meaningful rethrow
        try
        {
            complaint.validate();
        }
        catch (const invalid_argument&)
        {
            cout << "[Validation Error] Maintenance complaint rejected.\n";
            throw;
        }

        if (!isValidDate(complaint.getComplaintDate()))
            throw invalid_argument("Invalid complaint date. Expected YYYY-MM-DD.");

        if (findRoomById(complaint.getRoomId()) == nullptr)
            throw invalid_argument("Room ID does not exist.");

        if (findStudentById(complaint.getStudentId()) == nullptr)
            throw invalid_argument("Student ID does not exist.");

        if (findMaintenanceById(complaint.getComplaintId()) != nullptr)
            throw invalid_argument("Complaint ID already exists.");

        complaints.push_back(complaint);
        if (complaint.getStatus() == "Pending")
            pendingMaintenanceQueue.push(complaint.getComplaintId());

        recordAction("Logged maintenance complaint " + complaint.getComplaintId());
        cout << "Maintenance complaint recorded successfully.\n";
    }

    void searchMaintenance(const string& id) const
    {
        printFoundOrMissing(findMaintenanceById(id), "Maintenance complaint not found.",
            [](const Maintenance& m) { m.displayMaintenance(); });
    }

    void assignMaintenanceStaff(const string& complaintId, const string& staffName,
                                const string& notes = "")
    {
        Maintenance* m = findMaintenanceById(complaintId);
        if (m == nullptr)
            throw invalid_argument("Complaint ID does not exist.");

        if (trimString(staffName).empty())
            throw invalid_argument("Staff name cannot be empty.");

        if (m->getStatus() != "Pending")
            throw invalid_argument("Invalid transition: Staff can only be assigned to Pending complaints.");

        m->assignStaff(staffName, notes);
        recordAction("Assigned " + staffName + " to " + complaintId);
        cout << "Maintenance staff assigned successfully.\n";
    }

    void updateMaintenanceStatus(const string& complaintId, const string& newStatus,
                                 const string& notes = "", const string& completionDate = "",
                                 double materialCost = 0.0)
    {
        Maintenance* m = findMaintenanceById(complaintId);
        if (m == nullptr)
            throw invalid_argument("Complaint ID does not exist.");

        string current = m->getStatus();
        bool allowed = false;

        if (current == "Assigned" && (newStatus == "In Progress" || newStatus == "Completed"))
            allowed = true;
        else if (current == "In Progress" && newStatus == "Completed")
            allowed = true;

        if (!allowed)
            throw invalid_argument("Invalid maintenance status transition from " + current + " to " + newStatus + ".");

        if (materialCost < 0.0)
            throw invalid_argument("Material cost cannot be negative.");

        if (newStatus == "Completed")
        {
            if (!isValidDate(completionDate) || completionDate < m->getComplaintDate())
                throw invalid_argument("Valid completion date (>= complaint date) is required.");
            m->setCompletionDate(completionDate);
            m->setMaterialCost(materialCost);
        }

        if (!notes.empty())
            m->setActionNotes(notes);

        m->setStatus(newStatus);
        recordAction("Updated complaint " + complaintId + " to " + newStatus);
        cout << "Maintenance status updated successfully.\n";
    }

    // Queue-based FIFO assignment of the next pending complaint
    string processNextPendingMaintenance(const string& staffName, const string& notes = "")
    {
        if (trimString(staffName).empty())
            throw invalid_argument("Staff name cannot be empty.");

        while (!pendingMaintenanceQueue.empty())
        {
            string nextId = pendingMaintenanceQueue.front();
            pendingMaintenanceQueue.pop();

            Maintenance* m = findMaintenanceById(nextId);
            if (m != nullptr && m->getStatus() == "Pending")
            {
                m->assignStaff(staffName, notes);
                recordAction("Queue assigned " + nextId + " to " + staffName);
                cout << "Assigned queued complaint " << nextId << " to " << staffName << ".\n";
                return nextId;
            }
        }

        throw runtime_error("No pending maintenance requests waiting in queue.");
    }

    void displayMaintenanceRequests() const
    {
        printAllOrEmpty(complaints, "No maintenance complaints recorded.",
            [](const Maintenance& m) { m.displayMaintenance(); });
    }

    void displayPendingMaintenance() const
    {
        cout << "\n----- PENDING MAINTENANCE REPORT -----\n";
        int pendingCount = recursiveCountPendingMaintenanceHelper(0);
        if (pendingCount == 0)
        {
            cout << "No pending or open maintenance complaints.\n";
            return;
        }

        int priorityCounts[PRIORITY_BUCKETS] = {0, 0, 0}; // 0:High, 1:Normal, 2:Low
        for (const auto& m : complaints)
        {
            if (m.getStatus() != "Completed")
            {
                m.displayMaintenance();
                if (m.getPriority() == "High") priorityCounts[0]++;
                else if (m.getPriority() == "Normal") priorityCounts[1]++;
                else priorityCounts[2]++;
            }
        }

        cout << "Open Summary -> High: " << priorityCounts[0]
             << " | Normal: " << priorityCounts[1]
             << " | Low: " << priorityCounts[2]
             << " | Total Open: " << pendingCount << endl;
    }

    // ================= SEARCHING, FILTERING & SORTING =================

    // Filter using function pointer
    void filterMaintenance(MaintenanceFilterFn predicate, const string& heading) const
    {
        cout << "\n----- " << heading << " -----\n";
        int matches = 0;
        for (const auto& m : complaints)
        {
            if (predicate(m))
            {
                m.displayMaintenance();
                matches++;
            }
        }
        if (matches == 0)
            cout << "No matching maintenance complaints found.\n";
    }

    // Overloaded filter by category or status
    void filterMaintenanceByField(const string& fieldType, const string& value) const
    {
        cout << "\n----- FILTERED MAINTENANCE (" << fieldType << " = " << value << ") -----\n";
        int matches = 0;
        for (const auto& m : complaints)
        {
            bool match = false;
            if (fieldType == "Category" && m.getCategory() == value) match = true;
            else if (fieldType == "Status" && m.getStatus() == value) match = true;
            else if (fieldType == "Date" && m.getComplaintDate() == value) match = true;

            if (match)
            {
                m.displayMaintenance();
                matches++;
            }
        }
        if (matches == 0)
            cout << "No matching maintenance records found.\n";
    }

    void sortStudentsByName()
    {
        if (students.empty())
        {
            cout << "No students to sort.\n";
            return;
        }
        sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) { return a.getName() < b.getName(); });
        cout << "Students sorted by name.\n";
        displayAllStudents();
    }

    void sortRoomsById()
    {
        if (rooms.empty())
        {
            cout << "No rooms to sort.\n";
            return;
        }
        sort(rooms.begin(), rooms.end()); // Uses Room::operator<
        cout << "Rooms sorted by Room ID.\n";
        displayAllRooms();
    }

    void sortFeesByDueDate()
    {
        if (fees.empty())
        {
            cout << "No fees to sort.\n";
            return;
        }
        sort(fees.begin(), fees.end(),
            [](const Fee& a, const Fee& b) { return a.getDueDate() < b.getDueDate(); });
        cout << "Fees sorted by due date.\n";
        displayFees(false);
    }

    void sortMaintenanceByPriority()
    {
        if (complaints.empty())
        {
            cout << "No maintenance complaints to sort.\n";
            return;
        }
        sort(complaints.begin(), complaints.end(),
            [](const Maintenance& a, const Maintenance& b)
            {
                if (a.getPriorityRank() != b.getPriorityRank())
                    return a.getPriorityRank() > b.getPriorityRank();
                return a.getComplaintDate() < b.getComplaintDate();
            });
        cout << "Maintenance complaints sorted by priority (High -> Normal -> Low).\n";
        displayMaintenanceRequests();
    }

    void sortMaintenanceByDate()
    {
        if (complaints.empty())
        {
            cout << "No maintenance complaints to sort.\n";
            return;
        }
        sort(complaints.begin(), complaints.end(),
            [](const Maintenance& a, const Maintenance& b)
            {
                return a.getComplaintDate() < b.getComplaintDate();
            });
        cout << "Maintenance complaints sorted by date.\n";
        displayMaintenanceRequests();
    }

    // ================= REPORTS =================

    // 1. Room occupancy report (uses dynamic memory & pointer arithmetic)
    void displayOccupancyReport() const
    {
        cout << "\n----- ROOM OCCUPANCY REPORT -----\n";
        if (rooms.empty())
        {
            cout << "No rooms registered.\n";
            return;
        }

        DynamicRoomSnapshotArray snapshots(rooms.size());
        int totalCap = 0;
        int totalOcc = 0;

        for (size_t i = 0; i < rooms.size(); ++i)
        {
            int occupied = getOccupiedBedCount(rooms[i].getRoomId());
            snapshots.setAt(i, {rooms[i].getRoomId(), occupied, rooms[i].getCapacity()});
            totalCap += rooms[i].getCapacity();
            totalOcc += occupied;
        }

        const RoomSnapshot* ptr = snapshots.beginPtr();
        for (size_t i = 0; i < snapshots.size(); ++i)
        {
            const RoomSnapshot* cur = ptr + i; // Pointer arithmetic
            cout << "Room ID: " << cur->roomId
                 << " | Occupied: " << cur->occupied
                 << " | Capacity: " << cur->capacity
                 << " | Vacant: " << (cur->capacity - cur->occupied)
                 << " | Occupancy: " << fixed << setprecision(1)
                 << calculateOccupancyPercentage(cur->occupied, cur->capacity) << "%"
                 << endl;
        }

        cout << "Total Capacity: " << totalCap
             << " | Total Occupied: " << totalOcc
             << " | Total Vacant: " << (totalCap - totalOcc)
             << " | Overall Occupancy: " << fixed << setprecision(1)
             << calculateOccupancyPercentage(totalOcc, totalCap) << "%" << endl;
    }

    // 2. Vacant room report
    void displayVacantRoomsReport() const
    {
        cout << "\n----- VACANT ROOMS REPORT -----\n";
        if (rooms.empty())
        {
            cout << "No rooms registered.\n";
            return;
        }

        int vacantRooms = 0;
        int totalVacantBeds = 0;
        for (const auto& r : rooms)
        {
            if (r.getStatus() == "Maintenance")
                continue;

            int occupied = getOccupiedBedCount(r.getRoomId());
            int vacant = r.getCapacity() - occupied;
            if (vacant > 0)
            {
                vacantRooms++;
                totalVacantBeds += vacant;
                cout << "Room ID: " << r.getRoomId()
                     << " | Hostel: " << r.getHostelId()
                     << " | Floor: " << r.getFloorNumber()
                     << " | Type: " << r.getRoomType()
                     << " | Available Beds: " << vacant << "/" << r.getCapacity()
                     << endl;
            }
        }

        if (vacantRooms == 0)
            cout << "No vacant rooms available.\n";
        else
            cout << "Total Vacant Rooms: " << vacantRooms
                 << " | Total Vacant Beds: " << totalVacantBeds << endl;
    }

    // 3. Student / resident list report
    void displayResidentListReport() const
    {
        cout << "\n----- RESIDENT LIST REPORT -----\n";
        if (students.empty())
        {
            cout << "No students registered.\n";
            return;
        }

        int activeResidents = 0;
        for (const auto& s : students)
        {
            string roomInfo = "Unallocated";
            for (const auto& a : allocations)
            {
                if (a.getStudentId() == s.getStudentId() && a.getStatus() == "Active")
                {
                    roomInfo = "Room " + a.getRoomId() + " (Checked in: " + a.getCheckInDate() + ")";
                    activeResidents++;
                    break;
                }
            }
            cout << "ID: " << s.getStudentId()
                 << " | Name: " << s.getName()
                 << " | Dept: " << s.getDepartment()
                 << " | Year: " << s.getYear()
                 << " | Allocation: " << roomInfo << endl;
        }
        cout << "Total Registered Students: " << students.size()
             << " | Active Residents: " << activeResidents << endl;
    }

    // 4. Fee dues report (uses template specialization and max_element)
    void displayFeeDuesReport() const
    {
        cout << "\n----- FEE DUES REPORT -----\n";
        if (fees.empty())
        {
            cout << "No fee records found.\n";
            return;
        }

        double totalDues = 0.0;
        int dueCount = 0;

        for (const auto& f : fees)
        {
            double balance = calculateOutstandingBalance(f.getFeeId());
            if (balance > 0.0)
            {
                SummaryPrinter<Fee>::printItem(f);
                cout << "   Due Date: " << f.getDueDate()
                     << " | Outstanding: Rs." << balance << endl;
                totalDues += balance;
                dueCount++;
            }
        }

        if (dueCount == 0)
        {
            cout << "All fees are fully settled. No outstanding dues.\n";
            return;
        }

        auto highestFeeIt = max_element(fees.begin(), fees.end(),
            [](const Fee& a, const Fee& b) { return b > a; }); // Uses Fee::operator>

        cout << "Total Accounts with Dues: " << dueCount
             << " | Total Outstanding: Rs." << totalDues << endl;
        if (highestFeeIt != fees.end())
            cout << "Highest Payable Fee Record: " << *highestFeeIt << endl;
    }

    // 5. Payment history report
    void displayPaymentHistoryReport() const
    {
        cout << "\n----- PAYMENT HISTORY REPORT -----\n";
        if (payments.empty())
        {
            cout << "No payment transactions recorded.\n";
            return;
        }

        double totalCompleted = 0.0;
        int completedCount = 0;

        for (const auto& p : payments)
        {
            p.displayPayment();
            if (p.getStatus() == "Completed")
            {
                totalCompleted += p.getAmountPaid();
                completedCount++;
            }
        }

        cout << "Total Transactions: " << payments.size()
             << " | Completed: " << completedCount
             << " | Total Collected: Rs." << totalCompleted << endl;
    }

    // 6. Block-wise hostel summary report (uses map & 2D floor-status array)
    void displayBlockWiseSummaryReport() const
    {
        cout << "\n----- BLOCK-WISE HOSTEL SUMMARY -----\n";
        if (hostels.empty())
        {
            cout << "No hostels registered.\n";
            return;
        }

        map<string, BlockSummary> blockMap;
        int floorStatusMatrix[MAX_REPORT_FLOORS][ROOM_STATUS_BUCKETS] = {};

        for (const auto& h : hostels)
        {
            BlockSummary bs{h.getHostelId(), h.getHostelName(), h.getBlockName(), 0, 0, 0, 0};
            blockMap[h.getHostelId()] = bs;
        }

        for (const auto& r : rooms)
        {
            auto it = blockMap.find(r.getHostelId());
            if (it != blockMap.end())
            {
                it->second.totalRooms++;
                it->second.totalCapacity += r.getCapacity();
                it->second.occupiedBeds += getOccupiedBedCount(r.getRoomId());
                if (r.getStatus() == "Maintenance")
                    it->second.maintenanceRooms++;
            }

            if (r.getFloorNumber() >= 1 && r.getFloorNumber() <= MAX_REPORT_FLOORS)
            {
                int floorIdx = r.getFloorNumber() - 1;
                int statusIdx = (r.getStatus() == "Available") ? 0
                              : (r.getStatus() == "Occupied") ? 1 : 2;
                floorStatusMatrix[floorIdx][statusIdx]++;
            }
        }

        for (map<string, BlockSummary>::const_iterator it = blockMap.begin(); it != blockMap.end(); ++it)
        {
            const BlockSummary& bs = it->second;
            cout << "Hostel: " << bs.hostelId << " (" << bs.hostelName << " - " << bs.blockName << ")\n"
                 << "  Rooms: " << bs.totalRooms
                 << " | Maintenance Rooms: " << bs.maintenanceRooms
                 << " | Capacity: " << bs.totalCapacity
                 << " | Occupied: " << bs.occupiedBeds
                 << " | Vacant: " << (bs.totalCapacity - bs.occupiedBeds) << endl;
        }

        cout << "\nFloor-wise Room Status Matrix:\n";
        for (int f = 0; f < MAX_REPORT_FLOORS; ++f)
        {
            int rowSum = floorStatusMatrix[f][0] + floorStatusMatrix[f][1] + floorStatusMatrix[f][2];
            if (rowSum > 0)
            {
                cout << "  Floor " << (f + 1)
                     << " -> Available: " << floorStatusMatrix[f][0]
                     << " | Occupied: " << floorStatusMatrix[f][1]
                     << " | Maintenance: " << floorStatusMatrix[f][2] << endl;
            }
        }
    }

    // 7. Polymorphic directory using base-class pointers (Person*)
    void displayPeopleDirectoryPolymorphic() const
    {
        cout << "\n----- POLYMORPHIC PEOPLE DIRECTORY -----\n";
        vector<const Person*> people;

        for (const auto& s : students)
            people.push_back(&s);
        for (const auto& stf : staffList)
            people.push_back(&stf);

        if (people.empty())
        {
            cout << "No people in directory.\n";
            return;
        }

        for (const Person* p : people)
        {
            cout << "[Role: " << p->getRole() << "]";
            p->displayProfile();
        }
        cout << "Total Person objects constructed: " << Person::getTotalPersonsCreated() << endl;
    }

    void displayRecentActivityLog() const
    {
        cout << "\n----- RECENT ACTIVITY LOG -----\n";
        if (activityLog.empty())
        {
            cout << "No activity recorded yet.\n";
            return;
        }
        for (list<string>::const_iterator it = activityLog.begin(); it != activityLog.end(); ++it)
            cout << " - " << *it << endl;

        if (!recentActionStack.empty())
            cout << "Latest Action: " << recentActionStack.top() << endl;
    }

    // ================= MEMBER 1 INTEGRATION ACCESSORS =================

    const vector<Student>& getStudents() const { return students; }
    const vector<Hostel>& getHostels() const { return hostels; }
    const vector<Floor>& getFloors() const { return floors; }
    const vector<Room>& getRooms() const { return rooms; }
    const vector<Allocation>& getAllocations() const { return allocations; }
    const vector<Fee>& getFees() const { return fees; }
    const vector<Payment>& getPayments() const { return payments; }
    const vector<Maintenance>& getComplaints() const { return complaints; }

    void setStudents(const vector<Student>& data) { students = data; rebuildIndexes(); }
    void setHostels(const vector<Hostel>& data) { hostels = data; rebuildIndexes(); }
    void setFloors(const vector<Floor>& data) { floors = data; rebuildIndexes(); }
    void setRooms(const vector<Room>& data) { rooms = data; rebuildIndexes(); }
    void setAllocations(const vector<Allocation>& data) { allocations = data; rebuildIndexes(); }
    void setFees(const vector<Fee>& data) { fees = data; rebuildIndexes(); }
    void setPayments(const vector<Payment>& data) { payments = data; rebuildIndexes(); }
    void setComplaints(const vector<Maintenance>& data) { complaints = data; rebuildIndexes(); }

    // Rebuild internal sets, queue, and balance map after Member 1 loads records from disk
    void rebuildIndexes()
    {
        registeredStudentIds.clear();
        for (const auto& s : students)
        {
            registeredStudentIds.insert(s.getStudentId());
            refreshStudentBalance(s.getStudentId());
        }

        registeredRoomIds.clear();
        for (const auto& r : rooms)
        {
            registeredRoomIds.insert(r.getRoomId());
            syncRoomAvailability(r.getRoomId());
        }

        while (!pendingMaintenanceQueue.empty())
            pendingMaintenanceQueue.pop();

        for (const auto& c : complaints)
        {
            if (c.getStatus() == "Pending")
                pendingMaintenanceQueue.push(c.getComplaintId());
        }
    }
};

inline int HostelManager::totalOperations = 0;

#endif
