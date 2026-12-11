#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>

#include "Management/HostelManager.h"
#include "Management/FileManager.h"

using namespace std;

// Safe input helpers to prevent infinite loops on invalid numeric/menu input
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
         << "1. Add Hostel\n"
         << "2. Search Hostel by ID\n"
         << "3. Update Hostel\n"
         << "4. Delete Hostel\n"
         << "5. Display All Hostels\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string id = readLine("Hostel ID: ");
        string name = readLine("Hostel Name: ");
        string block = readLine("Block Name: ");
        string addr = readLine("Address: ");
        int floors = readInt("Total Floors: ");
        manager.addHostel(Hostel(id, name, block, addr, floors));
        break;
    }
    case 2:
        manager.searchHostel(readLine("Enter Hostel ID: "));
        break;
    case 3:
    {
        string id = readLine("Existing Hostel ID: ");
        string name = readLine("New Hostel Name: ");
        string block = readLine("New Block Name: ");
        string addr = readLine("New Address: ");
        int floors = readInt("New Total Floors: ");
        manager.updateHostel(id, name, block, addr, floors);
        break;
    }
    case 4:
        manager.deleteHostel(readLine("Enter Hostel ID to delete: "));
        break;
    case 5:
        manager.displayAllHostels();
        break;
    default:
        cout << "Invalid Hostel Management option.\n";
    }
}

static void handleFloorMenu(HostelManager& manager)
{
    cout << "\n--- FLOOR MANAGEMENT ---\n"
         << "1. Add Floor\n"
         << "2. Search Floor by ID\n"
         << "3. Update Floor\n"
         << "4. Delete Floor\n"
         << "5. Display All Floors\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string fId = readLine("Floor ID: ");
        string hId = readLine("Hostel ID: ");
        int fNum = readInt("Floor Number: ");
        string fName = readLine("Floor Name: ");
        manager.addFloor(Floor(fId, hId, fNum, fName));
        break;
    }
    case 2:
        manager.searchFloor(readLine("Enter Floor ID: "));
        break;
    case 3:
    {
        string fId = readLine("Existing Floor ID: ");
        int fNum = readInt("New Floor Number: ");
        string fName = readLine("New Floor Name: ");
        manager.updateFloor(fId, fNum, fName);
        break;
    }
    case 4:
        manager.deleteFloor(readLine("Enter Floor ID to delete: "));
        break;
    case 5:
        manager.displayAllFloors();
        break;
    default:
        cout << "Invalid Floor Management option.\n";
    }
}

static void handleRoomMenu(HostelManager& manager)
{
    cout << "\n--- ROOM MANAGEMENT ---\n"
         << "1. Add Room\n"
         << "2. Search Room by ID\n"
         << "3. Update Room Status\n"
         << "4. Update Room Details\n"
         << "5. Delete Room\n"
         << "6. Display All Rooms\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string rId = readLine("Room ID: ");
        string hId = readLine("Hostel ID: ");
        int floor = readInt("Floor Number: ");
        int num = readInt("Room Number: ");
        string type = readLine("Room Type (e.g. Single/Double Sharing): ");
        int cap = readInt("Capacity: ");
        string fac = readLine("Facilities: ");
        string status = readLine("Initial Status (Available/Maintenance): ");
        manager.addRoom(Room(rId, hId, floor, num, type, cap, fac, status));
        break;
    }
    case 2:
        manager.searchRoom(readLine("Enter Room ID: "));
        break;
    case 3:
    {
        string rId = readLine("Room ID: ");
        string st = readLine("New Status (Available/Occupied/Maintenance): ");
        manager.updateRoomStatus(rId, st);
        break;
    }
    case 4:
    {
        string rId = readLine("Existing Room ID: ");
        string type = readLine("New Room Type: ");
        int cap = readInt("New Capacity: ");
        string fac = readLine("New Facilities: ");
        string st = readLine("New Status (Available/Occupied/Maintenance): ");
        manager.updateRoom(rId, type, cap, fac, st);
        break;
    }
    case 5:
        manager.deleteRoom(readLine("Enter Room ID to delete: "));
        break;
    case 6:
        manager.displayAllRooms();
        break;
    default:
        cout << "Invalid Room Management option.\n";
    }
}

static void handleStudentMenu(HostelManager& manager)
{
    cout << "\n--- STUDENT MANAGEMENT ---\n"
         << "1. Register Student\n"
         << "2. Update Student\n"
         << "3. Search Student by ID\n"
         << "4. Display All Students\n"
         << "5. Display Students (Recursive)\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string id = readLine("Student ID: ");
        string name = readLine("Name: ");
        string dept = readLine("Department: ");
        string phone = readLine("Phone (10 digits): ");
        string addr = readLine("Address: ");
        int year = readInt("Year (1-4): ");
        string gName = readLine("Guardian Name: ");
        string gPhone = readLine("Guardian Phone (10 digits): ");
        manager.addStudent(Student(id, name, dept, phone, addr, year, gName, gPhone));
        break;
    }
    case 2:
    {
        string id = readLine("Existing Student ID: ");
        string name = readLine("New Name: ");
        string dept = readLine("New Department: ");
        string phone = readLine("New Phone (10 digits): ");
        string addr = readLine("New Address: ");
        int year = readInt("New Year (1-4): ");
        string gName = readLine("New Guardian Name: ");
        string gPhone = readLine("New Guardian Phone (10 digits): ");
        manager.updateStudent(id, name, dept, phone, addr, year, gName, gPhone);
        break;
    }
    case 3:
        manager.searchStudent(readLine("Enter Student ID: "));
        break;
    case 4:
        manager.displayAllStudents();
        break;
    case 5:
        manager.recursiveDisplayStudents();
        break;
    default:
        cout << "Invalid Student Management option.\n";
    }
}

static void handleAllocationMenu(HostelManager& manager)
{
    cout << "\n--- ROOM ALLOCATION ---\n"
         << "1. Add Allocation (Pending/Active)\n"
         << "2. Cancel Pending Allocation\n"
         << "3. Search Allocation by ID\n"
         << "4. Display All Allocations\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string aId = readLine("Allocation ID: ");
        string sId = readLine("Student ID: ");
        string rId = readLine("Room ID: ");
        string aDate = readLine("Allocation Date (YYYY-MM-DD): ");
        string status = readLine("Status (Pending/Active): ");
        string inDate = (status == "Active") ? readLine("Check-in Date (YYYY-MM-DD): ") : "";
        manager.addAllocation(Allocation(aId, sId, rId, aDate, inDate, "", status));
        break;
    }
    case 2:
        manager.cancelAllocation(readLine("Enter Pending Allocation ID to cancel: "));
        break;
    case 3:
        manager.searchAllocation(readLine("Enter Allocation ID: "));
        break;
    case 4:
        manager.displayAllAllocations();
        break;
    default:
        cout << "Invalid Allocation option.\n";
    }
}

static void handleCheckInOutMenu(HostelManager& manager)
{
    cout << "\n--- CHECK-IN / CHECK-OUT ---\n"
         << "1. Check-in Student (Pending -> Active)\n"
         << "2. Check-out Student (Active -> Completed)\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string aId = readLine("Allocation ID: ");
        string date = readLine("Check-in Date (YYYY-MM-DD): ");
        manager.checkInStudent(aId, date);
        break;
    }
    case 2:
    {
        string aId = readLine("Allocation ID: ");
        string date = readLine("Check-out Date (YYYY-MM-DD): ");
        manager.checkOutStudent(aId, date);
        break;
    }
    default:
        cout << "Invalid Check-in / Check-out option.\n";
    }
}

static void handleFeeMenu(HostelManager& manager)
{
    cout << "\n--- FEE MANAGEMENT ---\n"
         << "1. Add Fee\n"
         << "2. Search Fee by ID\n"
         << "3. Display All Fees\n"
         << "4. Display Fees with Outstanding Dues\n"
         << "5. Calculate Payable Preview\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string fId = readLine("Fee ID: ");
        string sId = readLine("Student ID: ");
        string period = readLine("Billing Period: ");
        string due = readLine("Due Date (YYYY-MM-DD): ");
        double amt = readDouble("Amount: ");
        double conc = readDouble("Concession: ");
        manager.addFee(Fee(fId, sId, period, due, amt, conc));
        break;
    }
    case 2:
        manager.searchFee(readLine("Enter Fee ID: "));
        break;
    case 3:
        manager.displayFees(false);
        break;
    case 4:
        manager.displayFees(true);
        break;
    case 5:
    {
        double amt = readDouble("Gross Amount: ");
        double conc = readDouble("Concession: ");
        int late = readInt("Apply late surcharge? (1=Yes, 0=No): ");
        FeeFormulaFn fn = (late == 1) ? lateFeePayableFormula : standardPayableFormula;
        cout << "Calculated Payable: Rs." << manager.calculatePayableAmount(amt, conc, fn) << endl;
        break;
    }
    default:
        cout << "Invalid Fee option.\n";
    }
}

static void handlePaymentMenu(HostelManager& manager)
{
    cout << "\n--- PAYMENT MANAGEMENT ---\n"
         << "1. Record Payment\n"
         << "2. Cancel Pending Payment\n"
         << "3. View Student Outstanding Balance\n"
         << "4. Display Payment History\n"
         << "5. Generate Receipt\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string pId = readLine("Payment ID: ");
        string fId = readLine("Fee ID: ");
        string sId = readLine("Student ID: ");
        string date = readLine("Payment Date (YYYY-MM-DD): ");
        double amt = readDouble("Amount Paid: ");
        string method = readLine("Payment Method (Cash/UPI/Card/Bank): ");
        string status = readLine("Status (Pending/Completed/Failed): ");
        manager.addPayment(Payment(pId, fId, sId, date, amt, method, status));
        break;
    }
    case 2:
        manager.cancelPendingPayment(readLine("Enter Pending Payment ID: "));
        break;
    case 3:
    {
        string sId = readLine("Enter Student ID: ");
        cout << "Total Outstanding Balance for " << sId << ": Rs."
             << manager.calculateStudentTotalOutstanding(sId) << endl;
        break;
    }
    case 4:
        manager.displayPaymentHistory(readLine("Student ID (leave blank for all): "));
        break;
    case 5:
        manager.generateReceipt(readLine("Enter Payment ID: "));
        break;
    default:
        cout << "Invalid Payment option.\n";
    }
}

static void handleMaintenanceMenu(HostelManager& manager)
{
    cout << "\n--- MAINTENANCE MANAGEMENT ---\n"
         << "1. Log Maintenance Complaint\n"
         << "2. Assign Maintenance Staff\n"
         << "3. Process Next Queued Pending Complaint (FIFO)\n"
         << "4. Update Maintenance Status\n"
         << "5. Search Complaint by ID\n"
         << "6. Display All Complaints\n"
         << "7. Display Pending Complaints\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
    {
        string cId = readLine("Complaint ID: ");
        string rId = readLine("Room ID: ");
        string sId = readLine("Student ID: ");
        cout << "Suggested Categories: ";
        for (int i = 0; i < 5; ++i)
            cout << MAINTENANCE_CATEGORIES[i] << (i < 4 ? ", " : "\n");
        string cat = readLine("Category: ");
        string desc = readLine("Description: ");
        string date = readLine("Complaint Date (YYYY-MM-DD): ");
        string pr = readLine("Priority (Low/Normal/High): ");
        manager.addMaintenance(Maintenance(cId, rId, sId, cat, desc, date, pr, "Pending"));
        break;
    }
    case 2:
    {
        string cId = readLine("Complaint ID: ");
        string staff = readLine("Staff Name: ");
        string notes = readLine("Action Notes: ");
        manager.assignMaintenanceStaff(cId, staff, notes);
        break;
    }
    case 3:
    {
        string staff = readLine("Staff Name to assign next queued complaint: ");
        string notes = readLine("Action Notes: ");
        manager.processNextPendingMaintenance(staff, notes);
        break;
    }
    case 4:
    {
        string cId = readLine("Complaint ID: ");
        string st = readLine("New Status (In Progress/Completed): ");
        string notes = readLine("Action Notes: ");
        string compDate = "";
        double cost = 0.0;
        if (st == "Completed")
        {
            compDate = readLine("Completion Date (YYYY-MM-DD): ");
            cost = readDouble("Material Cost (0 if none): ");
        }
        manager.updateMaintenanceStatus(cId, st, notes, compDate, cost);
        break;
    }
    case 5:
        manager.searchMaintenance(readLine("Enter Complaint ID: "));
        break;
    case 6:
        manager.displayMaintenanceRequests();
        break;
    case 7:
        manager.displayPendingMaintenance();
        break;
    default:
        cout << "Invalid Maintenance option.\n";
    }
}

static void handleReportsMenu(const HostelManager& manager)
{
    cout << "\n--- REPORTS ---\n"
         << "1. Room Occupancy Report\n"
         << "2. Vacant Rooms Report\n"
         << "3. Student / Resident List Report\n"
         << "4. Fee Dues Report\n"
         << "5. Payment History Report\n"
         << "6. Pending Maintenance Report\n"
         << "7. Block-wise Hostel Summary Report\n"
         << "8. People Directory (Polymorphic)\n"
         << "9. Recent Activity Log\n";
    int choice = readInt("Select report: ");
    switch (choice)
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
    default:
        cout << "Invalid report option.\n";
    }
}

static void handleSearchSortMenu(HostelManager& manager)
{
    cout << "\n--- SEARCH AND SORT ---\n"
         << "1. Search Student by ID\n"
         << "2. Search Room by ID\n"
         << "3. Search Allocation by ID\n"
         << "4. Search Maintenance by ID\n"
         << "5. Filter High-Priority Maintenance\n"
         << "6. Filter Maintenance by Category/Status/Date\n"
         << "7. Sort Students by Name\n"
         << "8. Sort Rooms by Room ID\n"
         << "9. Sort Fees by Due Date\n"
         << "10. Sort Maintenance by Priority\n"
         << "11. Sort Maintenance by Date\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1: manager.searchStudent(readLine("Student ID: ")); break;
    case 2: manager.searchRoom(readLine("Room ID: ")); break;
    case 3: manager.searchAllocation(readLine("Allocation ID: ")); break;
    case 4: manager.searchMaintenance(readLine("Complaint ID: ")); break;
    case 5: manager.filterMaintenance(isHighPriorityComplaint, "HIGH PRIORITY MAINTENANCE"); break;
    case 6:
    {
        string field = readLine("Filter field (Category/Status/Date): ");
        string val = readLine("Filter value: ");
        manager.filterMaintenanceByField(field, val);
        break;
    }
    case 7: manager.sortStudentsByName(); break;
    case 8: manager.sortRoomsById(); break;
    case 9: manager.sortFeesByDueDate(); break;
    case 10: manager.sortMaintenanceByPriority(); break;
    case 11: manager.sortMaintenanceByDate(); break;
    default:
        cout << "Invalid Search/Sort option.\n";
    }
}

static void handlePersistenceMenu(HostelManager& manager)
{
    cout << "\n--- SAVE / LOAD DATA ---\n"
         << "1. Save all records (Text)\n"
         << "2. Load all records (Text)\n"
         << "3. Save all records (Binary)\n"
         << "4. Load all records (Binary)\n"
         << "5. Return to main menu\n";
    int choice = readInt("Select option: ");
    switch (choice)
    {
    case 1:
        FileManager::saveAllText(manager);
        cout << "All records saved to text files in 'data/'.\n";
        break;
    case 2:
        if (FileManager::loadAllText(manager))
            cout << "Records loaded from text files and indexes rebuilt.\n";
        else
            cout << "No text data files loaded.\n";
        break;
    case 3:
        FileManager::saveAllBinary(manager);
        cout << "All records saved to binary files in 'data/'.\n";
        break;
    case 4:
        if (FileManager::loadAllBinary(manager))
            cout << "Records loaded from binary files and indexes rebuilt.\n";
        else
            cout << "No binary data files loaded.\n";
        break;
    case 5:
        break;
    default:
        cout << "Invalid Save/Load option.\n";
    }
}

int main()
{
    HostelManager manager;
    int choice = 0;

    cout << "=========================================================\n";
    cout << " HOSTEL ROOM ALLOCATION & MAINTENANCE MANAGEMENT SYSTEM\n";
    cout << "=========================================================\n";

    do
    {
        cout << "\n==================== MAIN MENU ====================\n"
             << "1.  Hostel Management\n"
             << "2.  Floor Management\n"
             << "3.  Room Management\n"
             << "4.  Student Management\n"
             << "5.  Room Allocation\n"
             << "6.  Check-in / Check-out\n"
             << "7.  Room Transfer\n"
             << "8.  Fee Management\n"
             << "9.  Payment Management\n"
             << "10. Maintenance Management\n"
             << "11. Reports\n"
             << "12. Search and Sort\n"
             << "13. Save / Load Data (Text & Binary)\n"
             << "14. Exit\n"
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
            case 7:
            {
                string sId = readLine("Student ID: ");
                string newRoom = readLine("Target Room ID: ");
                string tDate = readLine("Transfer Date (YYYY-MM-DD): ");
                string newAllocId = readLine("New Allocation ID: ");
                manager.transferStudent(sId, newRoom, tDate, newAllocId);
                break;
            }
            case 8: handleFeeMenu(manager); break;
            case 9: handlePaymentMenu(manager); break;
            case 10: handleMaintenanceMenu(manager); break;
            case 11: handleReportsMenu(manager); break;
            case 12: handleSearchSortMenu(manager); break;
            case 13: handlePersistenceMenu(manager); break;
            case 14:
                cout << "Exiting Hostel Management System. Total operations: "
                     << HostelManager::getTotalOperations() << endl;
                break;
            default:
                cout << "Invalid menu selection (" << choice << "). Please enter 1 to 14.\n";
            }
        }
        catch (const exception& e)
        {
            cout << "Operation rejected: " << e.what() << endl;
        }
    } while (choice != 14);

    return 0;
}
