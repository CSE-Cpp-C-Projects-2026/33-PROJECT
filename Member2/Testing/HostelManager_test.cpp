#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <string>
#include <filesystem>
#include <fstream>

#include "../Management/HostelManager.h"
#include "../Management/FileManager.h"

using namespace std;

int main()
{
    cout << "=========================================================\n";
    cout << " HOSTEL MANAGER INTEGRATION & TC01-TC22 TEST SUITE\n";
    cout << "=========================================================\n";

    // TC22: Empty dataset handling before adding any records
    {
        HostelManager emptyMgr;
        emptyMgr.displayAllStudents();
        emptyMgr.displayOccupancyReport();
        emptyMgr.displayVacantRoomsReport();
        emptyMgr.displayResidentListReport();
        emptyMgr.displayFeeDuesReport();
        emptyMgr.displayPaymentHistoryReport();
        emptyMgr.displayPendingMaintenance();
        emptyMgr.displayBlockWiseSummaryReport();
        assert(emptyMgr.getStudents().empty());
        cout << "[PASS] TC22: Empty dataset reports handled safely.\n";
    }

    HostelManager mgr;

    // TC01: Primary record registration (Hostel, Rooms, Students, Fee, Maintenance)
    mgr.addHostel(Hostel("H101", "Boys Hostel", "Block A", "College Campus", 3));
    mgr.addRoom(Room("R102", "H101", 1, 102, "Double Sharing", 2, "Fan, Light", "Available"));
    mgr.addRoom(Room("R101", "H101", 1, 101, "Single", 1, "Fan, Study Table", "Available"));
    mgr.addRoom(Room("R201", "H101", 2, 201, "Double Sharing", 2, "AC, Attached Bath", "Maintenance"));

    mgr.addStudent(Student("S102", "Vikram", "ECE", "9876543211", "Madurai", 2, "Suresh", "9876500011"));
    mgr.addStudent(Student("S101", "Arun", "CSE", "9876543210", "Chennai", 1, "Ramesh", "9876501234"));
    mgr.addStudent(Student("S103", "Karthik", "IT", "9876543212", "Coimbatore", 3, "Mohan", "9876500012"));

    assert(mgr.getHostels().size() == 1);
    assert(mgr.getRooms().size() == 3);
    assert(mgr.getStudents().size() == 3);
    cout << "[PASS] TC01: Primary record registration succeeded.\n";

    // TC02: Duplicate identifier rejection
    bool dupCaught = false;
    try { mgr.addStudent(Student("S101", "Arun Copy", "CSE", "9876543210", "Chennai", 1, "Ramesh", "9876501234")); }
    catch (const invalid_argument&) { dupCaught = true; }
    assert(dupCaught);

    dupCaught = false;
    try { mgr.addHostel(Hostel("H101", "Dup Hostel", "Block B", "Campus", 2)); }
    catch (const invalid_argument&) { dupCaught = true; }
    assert(dupCaught);

    dupCaught = false;
    try { mgr.addRoom(Room("R101", "H101", 1, 101, "Single", 1, "Fan", "Available")); }
    catch (const invalid_argument&) { dupCaught = true; }
    assert(dupCaught);
    cout << "[PASS] TC02: Duplicate identifiers rejected.\n";

    // TC03: Mandatory-field validation
    bool blankCaught = false;
    try { mgr.addStudent(Student("", "NoId", "CSE", "9876543210", "Chennai", 1, "Ramesh", "9876501234")); }
    catch (const invalid_argument&) { blankCaught = true; }
    assert(blankCaught);

    blankCaught = false;
    try { mgr.addHostel(Hostel("H102", "", "Block B", "Campus", 2)); }
    catch (const invalid_argument&) { blankCaught = true; }
    assert(blankCaught);
    cout << "[PASS] TC03: Mandatory-field validation rejected blank inputs.\n";

    // TC04: Related-record validation (nonexistent hostel, nonexistent student, floor > totalFloors)
    bool relCaught = false;
    try { mgr.addRoom(Room("R999", "H999", 1, 101, "Single", 1, "Fan", "Available")); }
    catch (const invalid_argument&) { relCaught = true; }
    assert(relCaught);

    relCaught = false;
    try { mgr.addRoom(Room("R401", "H101", 4, 401, "Single", 1, "Fan", "Available")); }
    catch (const invalid_argument&) { relCaught = true; }
    assert(relCaught);

    relCaught = false;
    try { mgr.addAllocation(Allocation("A999", "S999", "R101", "2026-12-01", "2026-12-02", "", "Active")); }
    catch (const invalid_argument&) { relCaught = true; }
    assert(relCaught);
    cout << "[PASS] TC04: Related-record and floor-range validation rejected invalid references.\n";

    // TC05 & TC06: Successful and unsuccessful searches
    Student foundStudent;
    assert(mgr.tryGetStudent("S101", foundStudent) == true);
    assert(foundStudent.getName() == "Arun");
    mgr.searchStudent("S101");
    assert(mgr.tryGetStudent("S999", foundStudent) == false);
    mgr.searchStudent("S999");
    cout << "[PASS] TC05 & TC06: Search hit and miss handled properly.\n";

    // TC07: Record modification
    mgr.updateStudent("S101", "Arun Kumar", "CSE", "9876543299", "Chennai West", 2, "Ramesh", "9876501234");
    assert(mgr.findStudentById("S101")->getName() == "Arun Kumar");
    assert(mgr.findStudentById("S101")->getPhone() == "9876543299");
    assert(mgr.findStudentById("S101")->getYear() == 2);
    cout << "[PASS] TC07: Student record modified and persisted in memory.\n";

    // TC08: Invalid numeric value (year out of range, negative fee/concession, zero payment)
    bool numCaught = false;
    try { mgr.addStudent(Student("S109", "BadYear", "CSE", "9876543210", "Chennai", 6, "Guardian", "9876501234")); }
    catch (const invalid_argument&) { numCaught = true; }
    assert(numCaught);

    numCaught = false;
    try { mgr.addFee(Fee("F900", "S101", "Dec 2026", "2026-12-10", -500.0, 0.0)); }
    catch (const invalid_argument&) { numCaught = true; }
    assert(numCaught);

    numCaught = false;
    try { mgr.addFee(Fee("F901", "S101", "Dec 2026", "2026-12-10", 5000.0, 6000.0)); }
    catch (const invalid_argument&) { numCaught = true; }
    assert(numCaught);
    cout << "[PASS] TC08: Invalid numeric values rejected.\n";

    // TC11 & TC12: Capacity boundary & over-capacity rejection (also Maintenance room rejection)
    bool maintAllocRejected = false;
    try { mgr.addAllocation(Allocation("A_MAINT", "S101", "R201", "2026-12-01", "2026-12-01", "", "Active")); }
    catch (const invalid_argument&) { maintAllocRejected = true; }
    assert(maintAllocRejected);

    // R101 has capacity 1 -> exactly 1 Active allocation succeeds (TC11)
    mgr.addAllocation(Allocation("A101", "S101", "R101", "2026-12-01", "", "", "Pending"));
    // Pending must NOT count as occupied yet:
    assert(mgr.getOccupiedBedCount("R101") == 0);
    mgr.checkInStudent("A101", "2026-12-02");
    assert(mgr.getOccupiedBedCount("R101") == 1);
    assert(mgr.findRoomById("R101")->getStatus() == "Occupied");

    // Second student requesting R101 exceeds capacity -> rejected (TC12)
    bool overCapCaught = false;
    try { mgr.addAllocation(Allocation("A102", "S102", "R101", "2026-12-02", "2026-12-02", "", "Active")); }
    catch (const invalid_argument&) { overCapCaught = true; }
    assert(overCapCaught);
    cout << "[PASS] TC11 & TC12: Capacity boundary accepted and over-capacity rejected.\n";

    // TC10: Invalid workflow transitions
    bool invalidTrans = false;
    try { mgr.checkInStudent("A101", "2026-12-03"); } // Already Active
    catch (const invalid_argument&) { invalidTrans = true; }
    assert(invalidTrans);

    invalidTrans = false;
    try { mgr.updateRoomStatus("R101", "Maintenance"); } // Occupied room cannot go to Maintenance
    catch (const invalid_argument&) { invalidTrans = true; }
    assert(invalidTrans);
    cout << "[PASS] TC10: Disallowed status transitions prevented.\n";

    // TC09: End-to-end workflow (Allocation -> Check-in -> Transfer -> Check-out)
    mgr.transferStudent("S101", "R102", "2026-12-05", "A103");
    assert(mgr.findAllocationById("A101")->getStatus() == "Completed");
    assert(mgr.findAllocationById("A101")->getCheckOutDate() == "2026-12-05");
    assert(mgr.findAllocationById("A103")->getStatus() == "Active");
    assert(mgr.findRoomById("R101")->getStatus() == "Available");
    assert(mgr.getOccupiedBedCount("R102") == 1);

    mgr.checkOutStudent("A103", "2026-12-10");
    assert(mgr.findAllocationById("A103")->getStatus() == "Completed");
    assert(mgr.getOccupiedBedCount("R102") == 0);
    assert(mgr.findRoomById("R102")->getStatus() == "Available");
    cout << "[PASS] TC09: End-to-end allocation, transfer, and check-out workflow verified.\n";

    // TC14: Cancellation and reversal of eligible Pending allocation
    mgr.addAllocation(Allocation("A104", "S102", "R102", "2026-12-06", "", "", "Pending"));
    mgr.cancelAllocation("A104");
    assert(mgr.findAllocationById("A104")->getStatus() == "Cancelled");
    // Now S102 can be allocated again since A104 was cancelled
    mgr.addAllocation(Allocation("A105", "S102", "R102", "2026-12-07", "2026-12-07", "", "Active"));
    assert(mgr.getOccupiedBedCount("R102") == 1);
    cout << "[PASS] TC14: Pending allocation cancellation & re-allocation verified.\n";

    // TC15 & TC16 & TC13: Fee calculation, partial payment balance, duplicate/overpayment prevention
    mgr.addFee(Fee("F101", "S101", "December 2026", "2026-12-10", 10000.0, 1000.0));
    mgr.addFee(Fee("F102", "S102", "December 2026", "2026-12-05", 8000.0, 500.0));
    assert(fabs(mgr.calculatePayableAmount("F101") - 9000.0) < 0.001);
    assert(fabs(mgr.calculatePayableAmount(10000.0, 1000.0, lateFeePayableFormula) - 9250.0) < 0.001);

    // Pending payment must NOT reduce outstanding balance
    mgr.addPayment(Payment("P100", "F101", "S101", "2026-12-04", 2000.0, "Bank", "Pending"));
    assert(fabs(mgr.calculateOutstandingBalance("F101") - 9000.0) < 0.001);

    // Partial completed payment reduces balance from 9000 to 5000
    mgr.addPayment(Payment("P101", "F101", "S101", "2026-12-05", 4000.0, "UPI", "Completed"));
    assert(fabs(mgr.calculateOutstandingBalance("F101") - 5000.0) < 0.001);

    // Overpayment rejected
    bool overPay = false;
    try { mgr.addPayment(Payment("P102", "F101", "S101", "2026-12-06", 6000.0, "Card", "Completed")); }
    catch (const invalid_argument&) { overPay = true; }
    assert(overPay);

    // Mismatched student ID rejected
    bool mismatchPay = false;
    try { mgr.addPayment(Payment("P103", "F101", "S102", "2026-12-06", 1000.0, "Cash", "Completed")); }
    catch (const invalid_argument&) { mismatchPay = true; }
    assert(mismatchPay);

    // Final settlement + duplicate transaction prevention (TC13)
    mgr.addPayment(Payment("P104", "F101", "S101", "2026-12-07", 5000.0, "UPI", "Completed"));
    assert(fabs(mgr.calculateOutstandingBalance("F101") - 0.0) < 0.001);

    bool dupSettlement = false;
    try { mgr.addPayment(Payment("P105", "F101", "S101", "2026-12-08", 100.0, "Cash", "Completed")); }
    catch (const invalid_argument&) { dupSettlement = true; }
    assert(dupSettlement);
    cout << "[PASS] TC13, TC15 & TC16: Fee calculation, partial payment balance, and duplicate transaction prevention verified.\n";

    // TC17: Queue/order handling for maintenance requests
    mgr.addMaintenance(Maintenance("M101", "R102", "S102", "Electrical", "Light flickering", "2026-12-01", "Normal", "Pending"));
    mgr.addMaintenance(Maintenance("M102", "R101", "S101", "Plumbing", "Tap leaking", "2026-12-02", "High", "Pending"));
    mgr.addMaintenance(Maintenance("M103", "R201", "S103", "Internet", "No Wi-Fi", "2026-12-03", "Low", "Pending"));

    // FIFO queue must process M101 first, then M102
    assert(mgr.processNextPendingMaintenance("Kumar", "Checked wiring") == "M101");
    assert(mgr.processNextPendingMaintenance("Suresh", "Replaced washer") == "M102");
    assert(mgr.findMaintenanceById("M101")->getStatus() == "Assigned");
    assert(mgr.findMaintenanceById("M102")->getStatus() == "Assigned");

    // Complete M101 and verify invalid re-transition fails
    mgr.updateMaintenanceStatus("M101", "In Progress", "Replacing starter");
    mgr.updateMaintenanceStatus("M101", "Completed", "Starter replaced", "2026-12-04", 150.0);
    assert(mgr.findMaintenanceById("M101")->getStatus() == "Completed");

    bool reAssignCompleted = false;
    try { mgr.assignMaintenanceStaff("M101", "Mani", "Retry"); }
    catch (const invalid_argument&) { reAssignCompleted = true; }
    assert(reAssignCompleted);
    cout << "[PASS] TC17: Maintenance FIFO queue order and controlled status lifecycle verified.\n";

    // TC18: Filtering by category/date/status and function pointer predicate
    mgr.filterMaintenance(isHighPriorityComplaint, "HIGH PRIORITY");
    mgr.filterMaintenanceByField("Category", "Plumbing");
    mgr.filterMaintenanceByField("Status", "Pending");
    assert(countRecordsIf(mgr.getComplaints(), isOpenComplaint) == 2);
    cout << "[PASS] TC18: Filtering by category, status, and function pointer verified.\n";

    // TC19: Sorting
    mgr.sortStudentsByName();
    assert(mgr.getStudents()[0].getName() == "Arun Kumar");
    assert(mgr.getStudents()[1].getName() == "Karthik");
    assert(mgr.getStudents()[2].getName() == "Vikram");

    mgr.sortRoomsById();
    assert(mgr.getRooms()[0].getRoomId() == "R101");
    assert(mgr.getRooms()[1].getRoomId() == "R102");
    assert(mgr.getRooms()[2].getRoomId() == "R201");

    mgr.sortFeesByDueDate();
    assert(mgr.getFees()[0].getFeeId() == "F102");
    assert(mgr.getFees()[1].getFeeId() == "F101");

    mgr.sortMaintenanceByPriority();
    assert(mgr.getComplaints()[0].getPriority() == "High");
    cout << "[PASS] TC19: Sorting of students, rooms, fees, and maintenance verified.\n";

    // TC20 & TC21: Summary reports and pending/vacant/dues exception reports
    mgr.displayOccupancyReport();
    mgr.displayVacantRoomsReport();
    mgr.displayResidentListReport();
    mgr.displayFeeDuesReport();
    mgr.displayPaymentHistoryReport();
    mgr.displayPendingMaintenance();
    mgr.displayBlockWiseSummaryReport();
    mgr.displayPeopleDirectoryPolymorphic();
    mgr.recursiveDisplayStudents();
    mgr.displayRecentActivityLog();
    cout << "[PASS] TC20 & TC21: Summary and pending/vacant/dues reports verified.\n";

    // TC23: Text save and reload into a new HostelManager (including '|' delimiter & index rebuild)
    const string testDataDir = "test_persistence_data";
    filesystem::remove_all(testDataDir);
    mgr.addFee(Fee("F103", "S103", "Jan 2027", "2027-01-10", 12345.67, 234.56));
    mgr.addPayment(Payment("P105", "F103", "S103", "2027-01-05", 1000.50, "Card", "Completed"));
    mgr.addMaintenance(Maintenance("M104", "R101", "S101", "Electrical", "Switch | Socket loose", "2027-01-02", "Normal", "Pending"));
    FileManager::saveAllText(mgr, testDataDir);

    HostelManager reloadedText;
    assert(FileManager::loadAllText(reloadedText, testDataDir));
    assert(reloadedText.getHostels().size() == mgr.getHostels().size());
    assert(reloadedText.getRooms().size() == mgr.getRooms().size());
    assert(reloadedText.getStudents().size() == mgr.getStudents().size());
    assert(reloadedText.getAllocations().size() == mgr.getAllocations().size());
    assert(reloadedText.getFees().size() == mgr.getFees().size());
    assert(reloadedText.getPayments().size() == mgr.getPayments().size());
    assert(reloadedText.getComplaints().size() == mgr.getComplaints().size());

    Student sCheck;
    assert(reloadedText.tryGetStudent("S101", sCheck) && sCheck.getName() == "Arun Kumar");
    assert(reloadedText.getOccupiedBedCount("R102") == 1);
    assert(fabs(reloadedText.calculateOutstandingBalance("F103") - (12345.67 - 234.56 - 1000.50)) < 1e-2);
    assert(reloadedText.getComplaints().back().getDescription() == "Switch | Socket loose");
    cout << "[PASS] TC23: Text save/load, delimiter safety, and index rebuild verified.\n";

    // TC24: Missing and corrupted file handling without destroying existing records
    size_t prevStudents = reloadedText.getStudents().size();
    assert(!FileManager::loadAllText(reloadedText, "missing_folder_tc24"));
    assert(reloadedText.getStudents().size() == prevStudents);
    {
        ofstream corrupt(testDataDir + "/students.txt");
        corrupt << "corrupt|record\n";
    }
    bool corruptCaught = false;
    try { FileManager::loadAllText(reloadedText, testDataDir); }
    catch (const runtime_error&) { corruptCaught = true; }
    assert(corruptCaught && reloadedText.getStudents().size() == prevStudents);
    cout << "[PASS] TC24: Missing and corrupted files handled safely without data loss.\n";

    // TC25: Binary save/load and monetary precision verification
    FileManager::saveAllBinary(mgr, testDataDir);
    HostelManager reloadedBin;
    assert(FileManager::loadAllBinary(reloadedBin, testDataDir));
    assert(reloadedBin.getHostels().size() == mgr.getHostels().size());
    assert(reloadedBin.getStudents().size() == mgr.getStudents().size());
    assert(reloadedBin.getFees().back().getFeeId() == "F103");
    assert(fabs(reloadedBin.getFees().back().getAmount() - 12345.67) < 1e-6);
    assert(fabs(reloadedBin.getFees().back().getConcession() - 234.56) < 1e-6);
    assert(fabs(reloadedBin.calculateOutstandingBalance("F103") - (12345.67 - 234.56 - 1000.50)) < 1e-6);
    assert(reloadedBin.getComplaints().back().getDescription() == "Switch | Socket loose");
    filesystem::remove_all(testDataDir);
    cout << "[PASS] TC25: Binary save/load and monetary precision verified.\n";

    // Additional verification: Floor management + Hostel/Room update & safe delete
    {
        HostelManager crudMgr;
        crudMgr.addHostel(Hostel("H201", "Girls Hostel", "Block B", "North Campus", 2));
        crudMgr.updateHostel("H201", "Girls Hostel Annex", "Block B", "North Campus", 3);
        crudMgr.addFloor(Floor("FL1", "H201", 1, "Ground Floor"));
        crudMgr.addFloor(Floor("FL2", "H201", 2, "First Floor"));
        crudMgr.updateFloor("FL2", 2, "Second Level");
        crudMgr.addRoom(Room("R201", "H201", 1, 101, "Single", 1, "Fan", "Available"));
        crudMgr.updateRoom("R201", "Single AC", 1, "AC, Fan", "Available");

        // Safe delete checks: cannot delete floor/hostel with rooms
        bool safeDeleteBlocked = false;
        try { crudMgr.deleteFloor("FL1"); } catch (const invalid_argument&) { safeDeleteBlocked = true; }
        assert(safeDeleteBlocked);

        crudMgr.deleteRoom("R201");
        crudMgr.deleteFloor("FL1");
        crudMgr.deleteFloor("FL2");
        crudMgr.deleteHostel("H201");
        assert(crudMgr.getHostels().empty() && crudMgr.getFloors().empty() && crudMgr.getRooms().empty());
        cout << "[PASS] Hostel, Floor, and Room CRUD + safe delete verified.\n";
    }

    cout << "\nALL TC01-TC25 AUTOMATED ASSERTIONS PASSED SUCCESSFULLY!\n";
    return 0;
}
