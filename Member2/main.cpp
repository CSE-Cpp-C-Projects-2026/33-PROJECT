#include <iostream>
#include <limits>
#include "Management/HostelManager.h"
#include "Management/FileManager.h"
using namespace std;

template <typename T> static T read_num(const string& p) {
    T v; while (true) { cout << p; if (cin >> v) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return v; }
    cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid number.\n"; }
}
static string read_line(const string& p) { string s; cout << p; getline(cin, s); return trim_str(s); }

int main() {
    HostelManager mgr; int ch = 0;
    cout << "=== HOSTEL ROOM ALLOCATION & MAINTENANCE SYSTEM ===\n";
    do {
        cout << "\n1.AddHostel 2.AddRoom 3.AddStudent 4.Allocate 5.CheckIn 6.CheckOut\n7.Transfer  8.AddFee  9.PayFee    10.Complaint 11.Reports 12.Save/Load 13.Exit\n";
        ch = read_num<int>("Choice (1-13): ");
        try {
            if (ch == 1) mgr.add_hostel(Hostel(read_line("ID: "), read_line("Name: "), read_line("Block: "), read_line("Addr: "), read_num<int>("Floors: ")));
            else if (ch == 2) mgr.add_room(Room(read_line("RoomID: "), read_line("HostelID: "), read_num<int>("Floor: "), read_num<int>("Num: "), read_line("Type: "), read_num<int>("Cap: "), read_line("Fac: "), "Available"));
            else if (ch == 3) mgr.add_student(Student(read_line("ID: "), read_line("Name: "), read_line("Dept: "), read_line("Phone(10d): "), read_line("Addr: "), read_num<int>("Year(1-4): "), read_line("Guardian: "), read_line("GPhone: ")));
            else if (ch == 4) mgr.add_allocation(Allocation(read_line("AllocID: "), read_line("StudentID: "), read_line("RoomID: "), read_line("Date: "), "", "", "Pending"));
            else if (ch == 5) mgr.check_in(read_line("AllocID: "), read_line("Date: "));
            else if (ch == 6) mgr.check_out(read_line("AllocID: "), read_line("Date: "));
            else if (ch == 7) mgr.transfer_room(read_line("StudentID: "), read_line("NewRoom: "), read_line("Date: "), read_line("NewAllocID: "));
            else if (ch == 8) mgr.add_fee(Fee(read_line("FeeID: "), read_line("StudentID: "), read_line("Period: "), read_line("Due: "), read_num<double>("Amt: "), read_num<double>("Conc: ")));
            else if (ch == 9) mgr.add_payment(Payment(read_line("PayID: "), read_line("FeeID: "), read_line("StudentID: "), read_line("Date: "), read_num<double>("Paid: "), "UPI", "Completed"));
            else if (ch == 10) mgr.add_complaint(Maintenance(read_line("CompID: "), read_line("RoomID: "), read_line("StudentID: "), read_line("Cat: "), read_line("Desc: "), read_line("Date: "), read_line("Priority: "), "Pending"));
            else if (ch == 11) { mgr.show_summary(); mgr.show_people(); }
            else if (ch == 12) { if (read_num<int>("1=Save 2=Load: ") == 1) FileManager::save_all_text(mgr); else FileManager::load_all_text(mgr); }
            else if (ch != 13) cout << "Invalid choice.\n";
        } catch (const exception& e) { cout << "Error: " << e.what() << "\n"; }
    } while (ch != 13);
    return 0;
}
