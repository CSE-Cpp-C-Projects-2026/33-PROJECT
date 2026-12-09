#include <iostream>
#include <limits>
#include "Management/HostelManager.h"
#include "Management/FileManager.h"
using namespace std;

template <typename T> static T readNum(const string& p) {
    T v; while (true) { cout << p; if (cin >> v) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return v; }
    cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid numeric input.\n"; }
}
static string readLine(const string& p) { string s; cout << p; getline(cin, s); return trimString(s); }

int main() {
    HostelManager mgr; int ch = 0;
    cout << "=== HOSTEL ROOM ALLOCATION & MAINTENANCE SYSTEM ===\n";
    do {
        cout << "\n1.AddHostel 2.AddRoom 3.AddStudent 4.Allocate 5.CheckIn 6.CheckOut\n"
             << "7.Transfer  8.AddFee  9.PayFee    10.Complaint 11.Reports 12.Save/Load 13.Exit\n";
        ch = readNum<int>("Choice (1-13): ");
        try {
            if (ch == 1) mgr.addHostel(Hostel(readLine("ID: "), readLine("Name: "), readLine("Block: "), readLine("Addr: "), readNum<int>("Floors: ")));
            else if (ch == 2) mgr.addRoom(Room(readLine("RoomID: "), readLine("HostelID: "), readNum<int>("Floor: "), readNum<int>("Num: "), readLine("Type: "), readNum<int>("Cap: "), readLine("Fac: "), "Available"));
            else if (ch == 3) mgr.addStudent(Student(readLine("ID: "), readLine("Name: "), readLine("Dept: "), readLine("Phone(10d): "), readLine("Addr: "), readNum<int>("Year(1-4): "), readLine("Guardian: "), readLine("GPhone: ")));
            else if (ch == 4) mgr.addAllocation(Allocation(readLine("AllocID: "), readLine("StudentID: "), readLine("RoomID: "), readLine("Date: "), "", "", "Pending"));
            else if (ch == 5) mgr.checkIn(readLine("AllocID: "), readLine("Date: "));
            else if (ch == 6) mgr.checkOut(readLine("AllocID: "), readLine("Date: "));
            else if (ch == 7) mgr.transfer(readLine("StudentID: "), readLine("NewRoom: "), readLine("Date: "), readLine("NewAllocID: "));
            else if (ch == 8) mgr.addFee(Fee(readLine("FeeID: "), readLine("StudentID: "), readLine("Period: "), readLine("Due: "), readNum<double>("Amt: "), readNum<double>("Conc: ")));
            else if (ch == 9) mgr.addPayment(Payment(readLine("PayID: "), readLine("FeeID: "), readLine("StudentID: "), readLine("Date: "), readNum<double>("Paid: "), "UPI", "Completed"));
            else if (ch == 10) mgr.addMaintenance(Maintenance(readLine("CompID: "), readLine("RoomID: "), readLine("StudentID: "), readLine("Cat: "), readLine("Desc: "), readLine("Date: "), readLine("Priority: "), "Pending"));
            else if (ch == 11) { mgr.displaySummary(); mgr.displayPeople(); mgr.filterMaint(isHighPriorityComplaint); }
            else if (ch == 12) { if (readNum<int>("1=SaveText 2=LoadText: ") == 1) FileManager::saveAllText(mgr); else FileManager::loadAllText(mgr); }
            else if (ch != 13) cout << "Invalid menu selection.\n";
        } catch (const exception& e) { cout << "Operation rejected: " << e.what() << "\n"; }
    } while (ch != 13);
    return 0;
}
