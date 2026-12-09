#pragma once
#include <filesystem>
#include <fstream>
#include <sstream>
#include "HostelManager.h"
using namespace std;

class FileManager {
    static void writeStr(ofstream& o, const string& s) { size_t n = s.size(); o.write(reinterpret_cast<const char*>(&n), sizeof(n)); if (n) o.write(s.data(), n); }
    static string readStr(ifstream& i) {
        size_t n = 0; i.read(reinterpret_cast<char*>(&n), sizeof(n));
        if (!i || n > 100000) throw runtime_error("Corrupted binary string.");
        string s(n, '\0'); if (n) i.read(&s[0], n); if (!i) throw runtime_error("EOF."); return s;
    }
    template <typename T, typename W> static void saveT(const vector<T>& v, const string& p, W w) {
        ofstream o(p); if (!o) throw runtime_error("Cannot open " + p);
        for (const auto& x : v) w(o, x);
    }
    template <typename T, typename R> static bool loadT(const string& p, vector<T>& v, R r) {
        ifstream i(p); if (!i) { cout << "[Info] Missing " << p << "\n"; return false; }
        vector<T> tmp; string ln;
        try { while (getline(i, ln)) if (!trimString(ln).empty()) tmp.push_back(r(ln)); }
        catch (const exception&) { throw; }
        v = move(tmp); return true;
    }
    static vector<string> split(const string& ln) {
        vector<string> out; stringstream ss(ln); string f;
        while (getline(ss, f, '|')) out.push_back(f);
        if (!ln.empty() && ln.back() == '|') out.push_back("");
        return out;
    }
public:
    static void saveAllText(const HostelManager& m, const string& d = "data") {
        filesystem::create_directories(d);
        saveT(m.getHostels(), d + "/hostels.txt", [](ofstream& o, const Hostel& x) { o << x.getHostelId() << "|" << x.getHostelName() << "|" << x.getBlockName() << "|" << x.getAddress() << "|" << x.getTotalFloors() << "\n"; });
        saveT(m.getRooms(), d + "/rooms.txt", [](ofstream& o, const Room& x) { o << x.getRoomId() << "|" << x.getHostelId() << "|" << x.getFloorNumber() << "|" << x.getRoomNumber() << "|" << x.getRoomType() << "|" << x.getCapacity() << "|" << x.getFacilities() << "|" << x.getStatus() << "\n"; });
        saveT(m.getStudents(), d + "/students.txt", [](ofstream& o, const Student& x) { o << x.getStudentId() << "|" << x.getName() << "|" << x.getDepartment() << "|" << x.getPhone() << "|" << x.getAddress() << "|" << x.getYear() << "|" << x.getGuardianName() << "|" << x.getGuardianPhone() << "\n"; });
        saveT(m.getAllocations(), d + "/allocations.txt", [](ofstream& o, const Allocation& x) { o << x.getAllocationId() << "|" << x.getStudentId() << "|" << x.getRoomId() << "|" << x.getAllocationDate() << "|" << x.getCheckInDate() << "|" << x.getCheckOutDate() << "|" << x.getStatus() << "\n"; });
        saveT(m.getFees(), d + "/fees.txt", [](ofstream& o, const Fee& x) { o << x.getFeeId() << "|" << x.getStudentId() << "|" << x.getBillingPeriod() << "|" << x.getDueDate() << "|" << x.getAmount() << "|" << x.getConcession() << "\n"; });
        saveT(m.getPayments(), d + "/payments.txt", [](ofstream& o, const Payment& x) { o << x.getPaymentId() << "|" << x.getFeeId() << "|" << x.getStudentId() << "|" << x.getPaymentDate() << "|" << x.getAmountPaid() << "|" << x.getPaymentMethod() << "|" << x.getStatus() << "\n"; });
        saveT(m.getComplaints(), d + "/maintenance.txt", [](ofstream& o, const Maintenance& x) { o << x.getComplaintId() << "|" << x.getRoomId() << "|" << x.getStudentId() << "|" << x.getCategory() << "|" << x.getDescription() << "|" << x.getComplaintDate() << "|" << x.getPriority() << "|" << x.getStatus() << "\n"; });
    }
    static bool loadAllText(HostelManager& m, const string& d = "data") {
        vector<Hostel> h; vector<Room> r; vector<Student> s; vector<Allocation> a; vector<Fee> f; vector<Payment> p; vector<Maintenance> c;
        bool ok = loadT(d + "/hostels.txt", h, [](const string& l) { auto v = split(l); return Hostel(v[0], v[1], v[2], v[3], stoi(v[4])); });
        ok |= loadT(d + "/rooms.txt", r, [](const string& l) { auto v = split(l); return Room(v[0], v[1], stoi(v[2]), stoi(v[3]), v[4], stoi(v[5]), v[6], v[7]); });
        ok |= loadT(d + "/students.txt", s, [](const string& l) { auto v = split(l); return Student(v[0], v[1], v[2], v[3], v[4], stoi(v[5]), v[6], v[7]); });
        ok |= loadT(d + "/allocations.txt", a, [](const string& l) { auto v = split(l); return Allocation(v[0], v[1], v[2], v[3], v[4], v[5], v[6]); });
        ok |= loadT(d + "/fees.txt", f, [](const string& l) { auto v = split(l); return Fee(v[0], v[1], v[2], v[3], stod(v[4]), stod(v[5])); });
        ok |= loadT(d + "/payments.txt", p, [](const string& l) { auto v = split(l); return Payment(v[0], v[1], v[2], v[3], stod(v[4]), v[5], v[6]); });
        ok |= loadT(d + "/maintenance.txt", c, [](const string& l) { auto v = split(l); return Maintenance(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]); });
        if (ok) m.setData(move(h), move(r), move(s), move(a), move(f), move(p), move(c));
        return ok;
    }
};
