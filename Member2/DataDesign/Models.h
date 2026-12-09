#pragma once
#include <iostream>
#include <string>
using namespace std;

class Person {
protected:
    string id, name, phone;
    static inline int personCount = 0;
public:
    Person() { ++personCount; }
    Person(string id, string n, string p) : id(id), name(n), phone(p) { ++personCount; }
    virtual ~Person() = default;
    virtual void displayProfile() const { cout << "ID: " << id << " | Name: " << name << " | Phone: " << phone << "\n"; }
    string getId() const { return id; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    static int getPersonCount() { return personCount; }
};

class Student : public Person {
    string department, address, guardianName, guardianPhone;
    int year = 1;
public:
    Student() = default;
    Student(string id, string n, string dept, string p, string addr, int y, string gn, string gp)
        : Person(id, n, p), department(dept), address(addr), guardianName(gn), guardianPhone(gp), year(y) {}
    string getStudentId() const { return id; }
    string getDepartment() const { return department; }
    string getAddress() const { return address; }
    int getYear() const { return year; }
    string getGuardianName() const { return guardianName; }
    string getGuardianPhone() const { return guardianPhone; }
    void displayProfile() const override {
        cout << "[Role: Student] " << id << " | " << name << " | Dept: " << department << " | Yr: " << year << "\n";
    }
    bool operator==(const Student& o) const { return id == o.id; }
};

class MaintenanceStaff : public Person {
    string specialty; bool available = true;
public:
    MaintenanceStaff(string id, string n, string p, string sp, bool av) : Person(id, n, p), specialty(sp), available(av) {}
    void displayProfile() const override {
        cout << "[Role: Staff] " << id << " | " << name << " | " << specialty << " | " << (available ? "Available" : "Busy") << "\n";
    }
};

class Hostel {
    string hostelId, hostelName, blockName, address; int totalFloors = 1;
public:
    Hostel() = default;
    Hostel(string id, string n, string b, string a, int f) : hostelId(id), hostelName(n), blockName(b), address(a), totalFloors(f) {}
    string getHostelId() const { return hostelId; }
    string getHostelName() const { return hostelName; }
    string getBlockName() const { return blockName; }
    string getAddress() const { return address; }
    int getTotalFloors() const { return totalFloors; }
    bool operator==(const Hostel& o) const { return hostelId == o.hostelId; }
};

class Room {
    string roomId, hostelId, roomType, facilities, status = "Available";
    int floorNumber = 1, roomNumber = 1, capacity = 1;
public:
    Room() = default;
    Room(string rid, string hid, int fl, int num, string rt, int cap, string fac, string st)
        : roomId(rid), hostelId(hid), roomType(rt), facilities(fac), status(st), floorNumber(fl), roomNumber(num), capacity(cap) {}
    string getRoomId() const { return roomId; }
    string getHostelId() const { return hostelId; }
    int getFloorNumber() const { return floorNumber; }
    int getRoomNumber() const { return roomNumber; }
    string getRoomType() const { return roomType; }
    int getCapacity() const { return capacity; }
    string getFacilities() const { return facilities; }
    string getStatus() const { return status; }
    void setStatus(const string& s) { status = s; }
    bool operator<(const Room& o) const { return roomId < o.roomId; }
    bool operator==(const Room& o) const { return roomId == o.roomId; }
};

class Allocation {
    string allocationId, studentId, roomId, allocationDate, checkInDate, checkOutDate, status = "Pending";
public:
    Allocation() = default;
    Allocation(string aid, string sid, string rid, string ad, string ci, string co, string st)
        : allocationId(aid), studentId(sid), roomId(rid), allocationDate(ad), checkInDate(ci), checkOutDate(co), status(st) {}
    string getAllocationId() const { return allocationId; }
    string getStudentId() const { return studentId; }
    string getRoomId() const { return roomId; }
    string getAllocationDate() const { return allocationDate; }
    string getCheckInDate() const { return checkInDate; }
    string getCheckOutDate() const { return checkOutDate; }
    string getStatus() const { return status; }
    void setCheckInDate(const string& d) { checkInDate = d; }
    void setCheckOutDate(const string& d) { checkOutDate = d; }
    void setStatus(const string& s) { status = s; }
    bool operator==(const Allocation& o) const { return allocationId == o.allocationId; }
};

class Fee {
    string feeId, studentId, billingPeriod, dueDate; double amount = 0.0, concession = 0.0;
public:
    Fee() = default;
    Fee(string fid, string sid, string bp, string dd, double amt, double conc)
        : feeId(fid), studentId(sid), billingPeriod(bp), dueDate(dd), amount(amt), concession(conc) {}
    string getFeeId() const { return feeId; }
    string getStudentId() const { return studentId; }
    string getBillingPeriod() const { return billingPeriod; }
    string getDueDate() const { return dueDate; }
    double getAmount() const { return amount; }
    double getConcession() const { return concession; }
    double getPayable() const { return amount - concession; }
    bool operator>(const Fee& o) const { return getPayable() > o.getPayable(); }
    bool operator==(const Fee& o) const { return feeId == o.feeId; }
    friend void printFeeAuditSummary(const Fee& f) { cout << "[Audit] " << f.feeId << " | Gross: " << f.amount << " | Conc: " << f.concession << " | Net: " << f.getPayable() << "\n"; }
    friend ostream& operator<<(ostream& os, const Fee& f) { return os << f.feeId << " (" << f.studentId << ") Net: Rs." << f.getPayable() << " Due: " << f.dueDate; }
};

class Payment {
    string paymentId, feeId, studentId, paymentDate, paymentMethod, status; double amountPaid = 0.0;
public:
    Payment() = default;
    Payment(string pid, string fid, string sid, string pd, double amt, string pm, string st)
        : paymentId(pid), feeId(fid), studentId(sid), paymentDate(pd), paymentMethod(pm), status(st), amountPaid(amt) {}
    string getPaymentId() const { return paymentId; }
    string getFeeId() const { return feeId; }
    string getStudentId() const { return studentId; }
    string getPaymentDate() const { return paymentDate; }
    double getAmountPaid() const { return amountPaid; }
    string getPaymentMethod() const { return paymentMethod; }
    string getStatus() const { return status; }
    void setStatus(const string& s) { status = s; }
    bool operator==(const Payment& o) const { return paymentId == o.paymentId; }
};

class Maintenance {
    string complaintId, roomId, studentId, category, description, complaintDate, priority, status = "Pending", assignedStaff, actionNotes, completionDate;
    double materialCost = 0.0;
public:
    Maintenance() = default;
    Maintenance(string cid, string rid, string sid, string cat, string desc, string cd, string pr, string st, string staff = "", string notes = "", string comp = "", double cost = 0.0)
        : complaintId(cid), roomId(rid), studentId(sid), category(cat), description(desc), complaintDate(cd), priority(pr), status(st), assignedStaff(staff), actionNotes(notes), completionDate(comp), materialCost(cost) {}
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
    void setStatus(const string& s) { status = s; }
    void setAssignedStaff(const string& s) { assignedStaff = s; }
    void setActionNotes(const string& s) { actionNotes = s; }
    void setCompletionDate(const string& d) { completionDate = d; }
    void setMaterialCost(double c) { materialCost = c; }
    bool operator==(const Maintenance& o) const { return complaintId == o.complaintId; }
};
