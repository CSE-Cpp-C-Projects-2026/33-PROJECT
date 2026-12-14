#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>

#include "Management/HostelManager.h"
#include "Management/FileManager.h"

using namespace std;

template <typename T>
static T readNumber(const string& prompt, const string& kind)
{
    T value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid numeric input. Please enter a valid " << kind << ".\n";
    }
}

static int readInt(const string& prompt) { return readNumber<int>(prompt, "integer"); }
static double readDouble(const string& prompt) { return readNumber<double>(prompt, "number"); }

static string readLine(const string& prompt)
{
    string value;
    cout << prompt;
    getline(cin, value);
    return trimString(value);
}

static void handleHostelMenu(HostelManager& manager)
{
    cout << "\n--- HOSTEL MANAGEMENT ---\n"
         << "1. Add Hostel\n2. Search Hostel by ID\n3. Update Hostel\n4. Delete Hostel\n5. Display All Hostels\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string id = readLine("Hostel ID: "), name = readLine("Hostel Name: "),
               block = readLine("Block Name: "), addr = readLine("Address: ");
        int floors = readInt("Total Floors: ");
        manager.addHostel(Hostel(id, name, block, addr, floors));
    } else if (choice == 2) manager.searchHostel(readLine("Enter Hostel ID: "));
    else if (choice == 3) {
        string id = readLine("Existing Hostel ID: "), name = readLine("New Hostel Name: "),
               block = readLine("New Block Name: "), addr = readLine("New Address: ");
        int floors = readInt("New Total Floors: ");
        manager.updateHostel(id, name, block, addr, floors);
    } else if (choice == 4) manager.deleteHostel(readLine("Enter Hostel ID to delete: "));
    else if (choice == 5) manager.displayAllHostels();
    else cout << "Invalid Hostel Management option.\n";
}

static void handleFloorMenu(HostelManager& manager)
{
    cout << "\n--- FLOOR MANAGEMENT ---\n"
         << "1. Add Floor\n2. Search Floor by ID\n3. Update Floor\n4. Delete Floor\n5. Display All Floors\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string fId = readLine("Floor ID: "), hId = readLine("Hostel ID: ");
        int fNum = readInt("Floor Number: ");
        string fName = readLine("Floor Name: ");
        manager.addFloor(Floor(fId, hId, fNum, fName));
    } else if (choice == 2) manager.searchFloor(readLine("Enter Floor ID: "));
    else if (choice == 3) {
        string fId = readLine("Existing Floor ID: ");
        int fNum = readInt("New Floor Number: ");
        string fName = readLine("New Floor Name: ");
        manager.updateFloor(fId, fNum, fName);
    } else if (choice == 4) manager.deleteFloor(readLine("Enter Floor ID to delete: "));
    else if (choice == 5) manager.displayAllFloors();
    else cout << "Invalid Floor Management option.\n";
}

static void handleRoomMenu(HostelManager& manager)
{
    cout << "\n--- ROOM MANAGEMENT ---\n"
         << "1. Add Room\n2. Search Room by ID\n3. Update Room Status\n"
         << "4. Update Room Details\n5. Delete Room\n6. Display All Rooms\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string rId = readLine("Room ID: "), hId = readLine("Hostel ID: ");
        int floor = readInt("Floor Number: "), num = readInt("Room Number: ");
        string type = readLine("Room Type (e.g. Single/Double Sharing): ");
        int cap = readInt("Capacity: ");
        string fac = readLine("Facilities: "), status = readLine("Initial Status (Available/Maintenance): ");
        manager.addRoom(Room(rId, hId, floor, num, type, cap, fac, status));
    } else if (choice == 2) manager.searchRoom(readLine("Enter Room ID: "));
    else if (choice == 3) {
        string rId = readLine("Room ID: "), st = readLine("New Status (Available/Occupied/Maintenance): ");
        manager.updateRoomStatus(rId, st);
    } else if (choice == 4) {
        string rId = readLine("Existing Room ID: "), type = readLine("New Room Type: ");
        int cap = readInt("New Capacity: ");
        string fac = readLine("New Facilities: "), st = readLine("New Status (Available/Occupied/Maintenance): ");
        manager.updateRoom(rId, type, cap, fac, st);
    } else if (choice == 5) manager.deleteRoom(readLine("Enter Room ID to delete: "));
    else if (choice == 6) manager.displayAllRooms();
    else cout << "Invalid Room Management option.\n";
}

static void handleStudentMenu(HostelManager& manager)
{
    cout << "\n--- STUDENT MANAGEMENT ---\n"
         << "1. Register Student\n2. Update Student\n3. Search Student by ID\n"
         << "4. Display All Students\n5. Display Students (Recursive)\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string id = readLine("Student ID: "), name = readLine("Name: "), dept = readLine("Department: "),
               phone = readLine("Phone (10 digits): "), addr = readLine("Address: ");
        int year = readInt("Year (1-4): ");
        string gName = readLine("Guardian Name: "), gPhone = readLine("Guardian Phone (10 digits): ");
        manager.addStudent(Student(id, name, dept, phone, addr, year, gName, gPhone));
    } else if (choice == 2) {
        string id = readLine("Existing Student ID: "), name = readLine("New Name: "), dept = readLine("New Department: "),
               phone = readLine("New Phone (10 digits): "), addr = readLine("New Address: ");
        int year = readInt("New Year (1-4): ");
        string gName = readLine("New Guardian Name: "), gPhone = readLine("New Guardian Phone (10 digits): ");
        manager.updateStudent(id, name, dept, phone, addr, year, gName, gPhone);
    } else if (choice == 3) manager.searchStudent(readLine("Enter Student ID: "));
    else if (choice == 4) manager.displayAllStudents();
    else if (choice == 5) manager.recursiveDisplayStudents();
    else cout << "Invalid Student Management option.\n";
}

static void handleAllocationMenu(HostelManager& manager)
{
    cout << "\n--- ROOM ALLOCATION ---\n"
         << "1. Add Allocation (Pending/Active)\n2. Cancel Pending Allocation\n"
         << "3. Search Allocation by ID\n4. Display All Allocations\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string aId = readLine("Allocation ID: "), sId = readLine("Student ID: "),
               rId = readLine("Room ID: "), aDate = readLine("Allocation Date (YYYY-MM-DD): "),
               status = readLine("Status (Pending/Active): ");
        string inDate = (status == "Active") ? readLine("Check-in Date (YYYY-MM-DD): ") : "";
        manager.addAllocation(Allocation(aId, sId, rId, aDate, inDate, "", status));
    } else if (choice == 2) manager.cancelAllocation(readLine("Enter Pending Allocation ID to cancel: "));
    else if (choice == 3) manager.searchAllocation(readLine("Enter Allocation ID: "));
    else if (choice == 4) manager.displayAllAllocations();
    else cout << "Invalid Allocation option.\n";
}

static void handleCheckInOutMenu(HostelManager& manager)
{
    cout << "\n--- CHECK-IN / CHECK-OUT ---\n"
         << "1. Check-in Student (Pending -> Active)\n2. Check-out Student (Active -> Completed)\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string aId = readLine("Allocation ID: "), date = readLine("Check-in Date (YYYY-MM-DD): ");
        manager.checkInStudent(aId, date);
    } else if (choice == 2) {
        string aId = readLine("Allocation ID: "), date = readLine("Check-out Date (YYYY-MM-DD): ");
        manager.checkOutStudent(aId, date);
    } else cout << "Invalid Check-in / Check-out option.\n";
}

static void handleFeeMenu(HostelManager& manager)
{
    cout << "\n--- FEE MANAGEMENT ---\n"
         << "1. Add Fee\n2. Search Fee by ID\n3. Display All Fees\n"
         << "4. Display Fees with Outstanding Dues\n5. Calculate Payable Preview\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string fId = readLine("Fee ID: "), sId = readLine("Student ID: "),
               period = readLine("Billing Period: "), due = readLine("Due Date (YYYY-MM-DD): ");
        double amt = readDouble("Amount: "), conc = readDouble("Concession: ");
        manager.addFee(Fee(fId, sId, period, due, amt, conc));
    } else if (choice == 2) manager.searchFee(readLine("Enter Fee ID: "));
    else if (choice == 3) manager.displayFees(false);
    else if (choice == 4) manager.displayFees(true);
    else if (choice == 5) {
        double amt = readDouble("Gross Amount: "), conc = readDouble("Concession: ");
        int late = readInt("Apply late surcharge? (1=Yes, 0=No): ");
        FeeFormulaFn fn = (late == 1) ? lateFeePayableFormula : standardPayableFormula;
        cout << "Calculated Payable: Rs." << manager.calculatePayableAmount(amt, conc, fn) << endl;
    } else cout << "Invalid Fee option.\n";
}

static void handlePaymentMenu(HostelManager& manager)
{
    cout << "\n--- PAYMENT MANAGEMENT ---\n"
         << "1. Record Payment\n2. Cancel Pending Payment\n3. View Student Outstanding Balance\n"
         << "4. Display Payment History\n5. Generate Receipt\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string pId = readLine("Payment ID: "), fId = readLine("Fee ID: "),
               sId = readLine("Student ID: "), date = readLine("Payment Date (YYYY-MM-DD): ");
        double amt = readDouble("Amount Paid: ");
        string method = readLine("Payment Method (Cash/UPI/Card/Bank): "),
               status = readLine("Status (Pending/Completed/Failed): ");
        manager.addPayment(Payment(pId, fId, sId, date, amt, method, status));
    } else if (choice == 2) manager.cancelPendingPayment(readLine("Enter Pending Payment ID: "));
    else if (choice == 3) {
        string sId = readLine("Enter Student ID: ");
        cout << "Total Outstanding Balance for " << sId << ": Rs."
             << manager.calculateStudentTotalOutstanding(sId) << endl;
    } else if (choice == 4) manager.displayPaymentHistory(readLine("Student ID (leave blank for all): "));
    else if (choice == 5) manager.generateReceipt(readLine("Enter Payment ID: "));
    else cout << "Invalid Payment option.\n";
}

static void handleMaintenanceMenu(HostelManager& manager)
{
    cout << "\n--- MAINTENANCE MANAGEMENT ---\n"
         << "1. Log Maintenance Complaint\n2. Assign Maintenance Staff\n"
         << "3. Process Next Queued Pending Complaint (FIFO)\n4. Update Maintenance Status\n"
         << "5. Search Complaint by ID\n6. Display All Complaints\n7. Display Pending Complaints\n";
    int choice = readInt("Select option: ");
    if (choice == 1) {
        string cId = readLine("Complaint ID: "), rId = readLine("Room ID: "), sId = readLine("Student ID: ");
        cout << "Suggested Categories: ";
        for (int i = 0; i < 5; ++i) cout << MAINTENANCE_CATEGORIES[i] << (i < 4 ? ", " : "\n");
        string cat = readLine("Category: "), desc = readLine("Description: "),
               date = readLine("Complaint Date (YYYY-MM-DD): "), pr = readLine("Priority (Low/Normal/High): ");
        manager.addMaintenance(Maintenance(cId, rId, sId, cat, desc, date, pr, "Pending"));
    } else if (choice == 2) {
        string cId = readLine("Complaint ID: "), staff = readLine("Staff Name: "), notes = readLine("Action Notes: ");
        manager.assignMaintenanceStaff(cId, staff, notes);
    } else if (choice == 3) {
        string staff = readLine("Staff Name to assign next queued complaint: "), notes = readLine("Action Notes: ");
        manager.processNextPendingMaintenance(staff, notes);
    } else if (choice == 4) {
        string cId = readLine("Complaint ID: "), st = readLine("New Status (In Progress/Completed): "),
               notes = readLine("Action Notes: "), compDate = "";
        double cost = 0.0;
        if (st == "Completed") {
            compDate = readLine("Completion Date (YYYY-MM-DD): ");
            cost = readDouble("Material Cost (0 if none): ");
        }
        manager.updateMaintenanceStatus(cId, st, notes, compDate, cost);
    } else if (choice == 5) manager.searchMaintenance(readLine("Enter Complaint ID: "));
    else if (choice == 6) manager.displayMaintenanceRequests();
    else if (choice == 7) manager.displayPendingMaintenance();
    else cout << "Invalid Maintenance option.\n";
}

static void handleReportsMenu(const HostelManager& manager)
{
    cout << "\n--- REPORTS ---\n"
         << "1. Room Occupancy Report\n2. Vacant Rooms Report\n3. Student / Resident List Report\n"
         << "4. Fee Dues Report\n5. Payment History Report\n6. Pending Maintenance Report\n"
         << "7. Block-wise Hostel Summary Report\n8. People Directory (Polymorphic)\n9. Recent Activity Log\n";
    switch (readInt("Select report: "))
    {
    case 1: manager.displayOccupancyReport(); break;
    case 2: manager.displayVacantRoomsReport(); break;
    case 3: manager.displayResidentListReport(); break;
    case 4: manager.displayFeeDuesReport(); break;
    case 5: manager.displayPaymentHistoryReport(); break;
    case 6: manager.displayPendingMaintenance(); break;
    case 7: manager.displayBlockWiseSummaryReport(); break;
    case 8: manager.displayPeopleDirectoryPolymorphic(); break;
    case 9: manager.displayRecentActivityLog(); break;
    default: cout << "Invalid report option.\n";
    }
}

static void handleSearchSortMenu(HostelManager& manager)
{
    cout << "\n--- SEARCH AND SORT ---\n"
         << "1. Search Student by ID\n2. Search Room by ID\n3. Search Allocation by ID\n"
         << "4. Search Maintenance by ID\n5. Filter High-Priority Maintenance\n"
         << "6. Filter Maintenance by Category/Status/Date\n7. Sort Students by Name\n"
         << "8. Sort Rooms by Room ID\n9. Sort Fees by Due Date\n"
         << "10. Sort Maintenance by Priority\n11. Sort Maintenance by Date\n";
    switch (readInt("Select option: "))
    {
    case 1: manager.searchStudent(readLine("Student ID: ")); break;
    case 2: manager.searchRoom(readLine("Room ID: ")); break;
    case 3: manager.searchAllocation(readLine("Allocation ID: ")); break;
    case 4: manager.searchMaintenance(readLine("Complaint ID: ")); break;
    case 5: manager.filterMaintenance(isHighPriorityComplaint, "HIGH PRIORITY MAINTENANCE"); break;
    case 6: {
        string field = readLine("Filter field (Category/Status/Date): "), val = readLine("Filter value: ");
        manager.filterMaintenanceByField(field, val);
        break;
    }
    case 7: manager.sortStudentsByName(); break;
    case 8: manager.sortRoomsById(); break;
    case 9: manager.sortFeesByDueDate(); break;
    case 10: manager.sortMaintenanceByPriority(); break;
    case 11: manager.sortMaintenanceByDate(); break;
    default: cout << "Invalid Search/Sort option.\n";
    }
}

static void handlePersistenceMenu(HostelManager& manager)
{
    cout << "\n--- SAVE / LOAD DATA ---\n"
         << "1. Save all records (Text)\n2. Load all records (Text)\n"
         << "3. Save all records (Binary)\n4. Load all records (Binary)\n5. Return to main menu\n";
    switch (readInt("Select option: "))
    {
    case 1: FileManager::saveAllText(manager); cout << "All records saved to text files in 'data/'.\n"; break;
    case 2: cout << (FileManager::loadAllText(manager) ? "Records loaded from text files and indexes rebuilt.\n" : "No text data files loaded.\n"); break;
    case 3: FileManager::saveAllBinary(manager); cout << "All records saved to binary files in 'data/'.\n"; break;
    case 4: cout << (FileManager::loadAllBinary(manager) ? "Records loaded from binary files and indexes rebuilt.\n" : "No binary data files loaded.\n"); break;
    case 5: break;
    default: cout << "Invalid Save/Load option.\n";
    }
}

int main()
{
    HostelManager manager;
    int choice = 0;

    cout << "=========================================================\n"
         << " HOSTEL ROOM ALLOCATION & MAINTENANCE MANAGEMENT SYSTEM\n"
         << "=========================================================\n";

    do
    {
        cout << "\n==================== MAIN MENU ====================\n"
             << "1.  Hostel Management\n2.  Floor Management\n3.  Room Management\n"
             << "4.  Student Management\n5.  Room Allocation\n6.  Check-in / Check-out\n"
             << "7.  Room Transfer\n8.  Fee Management\n9.  Payment Management\n"
             << "10. Maintenance Management\n11. Reports\n12. Search and Sort\n"
             << "13. Save / Load Data (Text & Binary)\n14. Exit\n"
             << "===================================================\n";

        choice = readInt("Enter your choice (1-14): ");

        try
        {
            switch (choice)
            {
            case 1: handleHostelMenu(manager); break;
            case 2: handleFloorMenu(manager); break;
            case 3: handleRoomMenu(manager); break;
            case 4: handleStudentMenu(manager); break;
            case 5: handleAllocationMenu(manager); break;
            case 6: handleCheckInOutMenu(manager); break;
            case 7: {
                string sId = readLine("Student ID: "), newRoom = readLine("Target Room ID: "),
                       tDate = readLine("Transfer Date (YYYY-MM-DD): "), newAllocId = readLine("New Allocation ID: ");
                manager.transferStudent(sId, newRoom, tDate, newAllocId);
                break;
            }
            case 8: handleFeeMenu(manager); break;
            case 9: handlePaymentMenu(manager); break;
            case 10: handleMaintenanceMenu(manager); break;
            case 11: handleReportsMenu(manager); break;
            case 12: handleSearchSortMenu(manager); break;
            case 13: handlePersistenceMenu(manager); break;
            case 14: cout << "Exiting Hostel Management System. Total operations: " << HostelManager::getTotalOperations() << endl; break;
            default: cout << "Invalid menu selection (" << choice << "). Please enter 1 to 14.\n";
            }
        }
        catch (const exception& e)
        {
            cout << "Operation rejected: " << e.what() << endl;
        }
    } while (choice != 14);

    return 0;
}
