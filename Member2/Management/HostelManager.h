#pragma once
#include <algorithm>
#include <iostream>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <stdexcept>
#include <vector>
#include "../DataDesign/Models.h"
#include "HostelUtils.h"
using namespace std;

typedef bool (*MaintenanceFilterFn)(const Maintenance&);
typedef double (*FeeFormulaFn)(double, double);
inline bool isHighPriorityComplaint(const Maintenance& m) { return m.getPriority() == "High"; }
inline double standardPayableFormula(double a, double c) { return a - c; }
inline double lateFeePayableFormula(double a, double c) { return (a - c) + 250.0; }

class HostelManager {
    vector<Student> students; vector<Hostel> hostels; vector<Room> rooms;
    vector<Allocation> allocations; vector<Fee> fees; vector<Payment> payments;
    vector<Maintenance> complaints; vector<MaintenanceStaff> staffList;
    set<string> studentIds, roomIds; queue<string> pendingQueue;
    stack<string> actionStack; list<string> activityLog; map<string, double> balanceMap;
    static inline int totalOperations = 0;

    void log(const string& s) { ++totalOperations; actionStack.push(s); activityLog.push_back(s); }
    template <typename T, typename G> static T* findId(vector<T>& v, const string& id, G g) {
        auto it = find_if(v.begin(), v.end(), [&](const T& x) { return g(x) == id; });
        return it != v.end() ? &(*it) : nullptr;
    }
    int occupiedBeds(const string& rid) const {
        return static_cast<int>(count_if(allocations.begin(), allocations.end(),
            [&](const Allocation& a) { return a.getRoomId() == rid && a.getStatus() == "Active"; }));
    }
    void syncRoom(const string& rid) {
        Room* r = findId(rooms, rid, [](const Room& x) { return x.getRoomId(); });
        if (r && r->getStatus() != "Maintenance") r->setStatus(occupiedBeds(rid) >= r->getCapacity() ? "Occupied" : "Available");
    }
    void recStudents(size_t i) const { if (i < students.size()) { students[i].displayProfile(); recStudents(i + 1); } }
    int recPending(size_t i) const { return i >= complaints.size() ? 0 : (complaints[i].getStatus() != "Completed") + recPending(i + 1); }
public:
    HostelManager() {
        staffList.emplace_back("STF01", "Kumar", "9876500001", "Electrical", true);
        staffList.emplace_back("STF02", "Suresh", "9876500002", "Plumbing", true);
    }
    static int getTotalOperations() { return totalOperations; }
    void addHostel(const Hostel& h) {
        if (isBlankString(h.getHostelId()) || isBlankString(h.getHostelName()) || h.getTotalFloors() <= 0) throw invalid_argument("Invalid hostel details.");
        if (findId(hostels, h.getHostelId(), [](const Hostel& x) { return x.getHostelId(); })) throw invalid_argument("Duplicate Hostel ID.");
        hostels.push_back(h); log("Added hostel " + h.getHostelId());
    }
    void addRoom(const Room& r) {
        if (isBlankString(r.getRoomId()) || r.getCapacity() <= 0) throw invalid_argument("Invalid room details.");
        if (roomIds.count(r.getRoomId())) throw invalid_argument("Duplicate Room ID.");
        Hostel* h = findId(hostels, r.getHostelId(), [](const Hostel& x) { return x.getHostelId(); });
        if (!h || r.getFloorNumber() < 1 || r.getFloorNumber() > h->getTotalFloors()) throw invalid_argument("Invalid hostel or floor.");
        rooms.push_back(r); roomIds.insert(r.getRoomId()); log("Added room " + r.getRoomId());
    }
    void addStudent(const Student& s) {
        if (isBlankString(s.getStudentId()) || isBlankString(s.getName()) || !isValidPhoneDigits(s.getPhone()) || s.getYear() < 1 || s.getYear() > 4)
            throw invalid_argument("Invalid student details.");
        if (studentIds.count(s.getStudentId())) throw invalid_argument("Duplicate Student ID.");
        students.push_back(s); studentIds.insert(s.getStudentId()); log("Added student " + s.getStudentId());
    }
    void addAllocation(const Allocation& a) {
        if (!studentIds.count(a.getStudentId())) throw invalid_argument("Unknown Student ID.");
        Room* r = findId(rooms, a.getRoomId(), [](const Room& x) { return x.getRoomId(); });
        if (!r || r->getStatus() == "Maintenance") throw invalid_argument("Room unavailable.");
        if (findId(allocations, a.getAllocationId(), [](const Allocation& x) { return x.getAllocationId(); })) throw invalid_argument("Duplicate Allocation ID.");
        if (a.getStatus() == "Active" && occupiedBeds(r->getRoomId()) >= r->getCapacity()) throw invalid_argument("Room capacity exceeded.");
        allocations.push_back(a); syncRoom(r->getRoomId()); log("Allocated " + a.getAllocationId());
    }
    void checkIn(const string& aid, const string& dt) {
        Allocation* a = findId(allocations, aid, [](const Allocation& x) { return x.getAllocationId(); });
        Room* r = a ? findId(rooms, a->getRoomId(), [](const Room& x) { return x.getRoomId(); }) : nullptr;
        if (!a || !r || a->getStatus() != "Pending" || occupiedBeds(r->getRoomId()) >= r->getCapacity()) throw invalid_argument("Check-in rejected.");
        a->setStatus("Active"); a->setCheckInDate(dt); syncRoom(r->getRoomId()); log("Checked in " + aid);
    }
    void checkOut(const string& aid, const string& dt) {
        Allocation* a = findId(allocations, aid, [](const Allocation& x) { return x.getAllocationId(); });
        if (!a || a->getStatus() != "Active") throw invalid_argument("Check-out rejected.");
        a->setStatus("Completed"); a->setCheckOutDate(dt); syncRoom(a->getRoomId()); log("Checked out " + aid);
    }
    void transfer(const string& sid, const string& newRid, const string& dt, const string& newAid) {
        for (auto& a : allocations) if (a.getStudentId() == sid && a.getStatus() == "Active") { a.setStatus("Transferred"); a.setCheckOutDate(dt); syncRoom(a.getRoomId()); }
        addAllocation(Allocation(newAid, sid, newRid, dt, dt, "", "Active"));
    }
    void cancelAlloc(const string& aid) {
        Allocation* a = findId(allocations, aid, [](const Allocation& x) { return x.getAllocationId(); });
        if (!a || a->getStatus() != "Pending") throw invalid_argument("Only Pending allocation can be cancelled.");
        a->setStatus("Cancelled"); log("Cancelled " + aid);
    }
    void addFee(const Fee& f) {
        if (!studentIds.count(f.getStudentId()) || f.getAmount() < 0 || f.getConcession() < 0 || f.getConcession() > f.getAmount())
            throw invalid_argument("Invalid fee record.");
        if (findId(fees, f.getFeeId(), [](const Fee& x) { return x.getFeeId(); })) throw invalid_argument("Duplicate Fee ID.");
        fees.push_back(f); balanceMap[f.getStudentId()] += f.getPayable(); log("Added fee " + f.getFeeId());
    }
    double feeBalance(const string& fid) const {
        const Fee* f = findId(const_cast<vector<Fee>&>(fees), fid, [](const Fee& x) { return x.getFeeId(); });
        if (!f) return 0.0;
        double paid = 0.0;
        for (const auto& p : payments) if (p.getFeeId() == fid && p.getStatus() == "Completed") paid += p.getAmountPaid();
        return max(0.0, f->getPayable() - paid);
    }
    void addPayment(const Payment& p) {
        if (p.getAmountPaid() <= 0 || findId(payments, p.getPaymentId(), [](const Payment& x) { return x.getPaymentId(); }))
            throw invalid_argument("Invalid or duplicate payment.");
        double bal = feeBalance(p.getFeeId());
        if (bal <= 0.0 || p.getAmountPaid() > bal) throw invalid_argument("Fee already paid or amount exceeds balance.");
        payments.push_back(p); balanceMap[p.getStudentId()] = max(0.0, balanceMap[p.getStudentId()] - p.getAmountPaid());
        cout << "Receipt: " << p.getPaymentId() << " | Paid: Rs." << p.getAmountPaid() << " | Balance: Rs." << feeBalance(p.getFeeId()) << "\n";
        log("Payment " + p.getPaymentId());
    }
    void addMaintenance(const Maintenance& m) {
        if (!roomIds.count(m.getRoomId()) || !studentIds.count(m.getStudentId()) || isBlankString(m.getDescription()))
            throw invalid_argument("Invalid complaint.");
        if (findId(complaints, m.getComplaintId(), [](const Maintenance& x) { return x.getComplaintId(); })) throw invalid_argument("Duplicate Complaint ID.");
        complaints.push_back(m); if (m.getStatus() == "Pending") pendingQueue.push(m.getComplaintId());
        log("Complaint " + m.getComplaintId());
    }
    void processNextMaintenance(const string& staff, const string& notes) {
        if (pendingQueue.empty()) { cout << "No pending complaints.\n"; return; }
        string cid = pendingQueue.front(); pendingQueue.pop();
        Maintenance* m = findId(complaints, cid, [](const Maintenance& x) { return x.getComplaintId(); });
        if (m) { m->setStatus("Assigned"); m->setAssignedStaff(staff); m->setActionNotes(notes); cout << "Assigned " << cid << " to " << staff << "\n"; }
    }
    void updateMaintenance(const string& cid, const string& st, const string& notes, const string& compDate, double cost) {
        Maintenance* m = findId(complaints, cid, [](const Maintenance& x) { return x.getComplaintId(); });
        if (!m || cost < 0) throw invalid_argument("Invalid complaint or cost.");
        m->setStatus(st); m->setActionNotes(notes); m->setCompletionDate(compDate); m->setMaterialCost(cost); log("Updated " + cid);
    }
    void sortRooms() { sort(rooms.begin(), rooms.end()); }
    void filterMaint(MaintenanceFilterFn fn) const { for (const auto& m : complaints) if (fn(m)) cout << m.getComplaintId() << " (" << m.getPriority() << ")\n"; }
    void displaySummary() const {
        cout << "Hostels: " << hostels.size() << " | Rooms: " << rooms.size() << " | Students: " << students.size()
             << " | Open Maint (rec): " << recPending(0) << "\n";
        DynamicRoomSnapshotArray snaps(rooms.size()); size_t idx = 0;
        for (RoomSnapshot* p = snaps.begin(); p != snaps.end(); ++p, ++idx) { p->roomId = rooms[idx].getRoomId(); p->occupied = occupiedBeds(p->roomId); p->capacity = rooms[idx].getCapacity(); }
    }
    void displayPeople() const {
        vector<const Person*> dir; for (const auto& s : students) dir.push_back(&s); for (const auto& st : staffList) dir.push_back(&st);
        for (const Person* p : dir) p->displayProfile();
    }
    const vector<Hostel>& getHostels() const { return hostels; }
    const vector<Room>& getRooms() const { return rooms; }
    const vector<Student>& getStudents() const { return students; }
    const vector<Allocation>& getAllocations() const { return allocations; }
    const vector<Fee>& getFees() const { return fees; }
    const vector<Payment>& getPayments() const { return payments; }
    const vector<Maintenance>& getComplaints() const { return complaints; }
    void setData(vector<Hostel> h, vector<Room> r, vector<Student> s, vector<Allocation> a, vector<Fee> f, vector<Payment> p, vector<Maintenance> m) {
        hostels = move(h); rooms = move(r); students = move(s); allocations = move(a); fees = move(f); payments = move(p); complaints = move(m);
        studentIds.clear(); for (const auto& x : students) studentIds.insert(x.getStudentId());
        roomIds.clear(); for (const auto& x : rooms) { roomIds.insert(x.getRoomId()); syncRoom(x.getRoomId()); }
    }
};
