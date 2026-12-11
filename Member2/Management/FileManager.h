#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "HostelManager.h"
#include "HostelUtils.h"

// Minimal persistence helper reusing Member 1's text (|) and binary formats
// for all 7 Member 2 models without modifying Member 1's branch or files.
class FileManager
{
private:
    static void writeStringBinary(ofstream& out, const string& str)
    {
        size_t len = str.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        if (len > 0)
            out.write(str.data(), static_cast<streamsize>(len));
    }

    static string readStringBinary(ifstream& in)
    {
        size_t len = 0;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (!in || len > 100000)
            throw runtime_error("Corrupted binary string length.");
        string str(len, '\0');
        if (len > 0)
            in.read(&str[0], static_cast<streamsize>(len));
        if (!in)
            throw runtime_error("Unexpected end of binary file.");
        return str;
    }

    template <typename T>
    static void writeVal(ofstream& out, const T& val)
    {
        out.write(reinterpret_cast<const char*>(&val), sizeof(val));
    }

    template <typename T>
    static T readVal(ifstream& in, const string& label)
    {
        T val{};
        in.read(reinterpret_cast<char*>(&val), sizeof(val));
        if (!in)
            throw runtime_error("Corrupted binary field: " + label);
        return val;
    }

    static string escapeText(const string& s)
    {
        string out;
        out.reserve(s.size());
        for (char c : s)
        {
            if (c == '\\' || c == '|')
                out.push_back('\\');
            out.push_back(c);
        }
        return out;
    }

    static vector<string> splitPipe(const string& line, size_t expected)
    {
        vector<string> fields;
        string current;
        for (size_t i = 0; i < line.size(); ++i)
        {
            if (line[i] == '\\' && i + 1 < line.size())
            {
                current.push_back(line[++i]);
            }
            else if (line[i] == '|')
            {
                fields.push_back(current);
                current.clear();
            }
            else
            {
                current.push_back(line[i]);
            }
        }
        fields.push_back(current);
        if (fields.size() != expected)
            throw runtime_error("Malformed text record: " + line);
        return fields;
    }

    template <typename T, typename WriteFn>
    static void saveText(const vector<T>& items, const string& path, WriteFn writeFn)
    {
        ofstream out(path);
        if (!out)
            throw runtime_error("Unable to open text file for writing: " + path);
        for (const auto& item : items)
            writeFn(out, item);
        if (!out)
            throw runtime_error("Failed while writing text file: " + path);
    }

    template <typename T, typename ReadFn>
    static bool loadText(const string& path, vector<T>& outItems, ReadFn readFn)
    {
        ifstream in(path);
        if (!in)
        {
            cout << "[Info] Text file not found (" << path << "). Keeping existing records.\n";
            return false;
        }
        vector<T> temp;
        string line;
        try
        {
            while (getline(in, line))
            {
                if (trimString(line).empty())
                    continue;
                temp.push_back(readFn(line));
            }
        }
        catch (const exception& ex)
        {
            throw runtime_error("Text file load error (" + path + "): " + ex.what());
        }
        outItems = temp;
        return true;
    }

    template <typename T, typename WriteFn>
    static void saveBinary(const vector<T>& items, const string& path, WriteFn writeFn)
    {
        ofstream out(path, ios::binary);
        if (!out)
            throw runtime_error("Unable to open binary file for writing: " + path);
        size_t count = items.size();
        writeVal(out, count);
        for (const auto& item : items)
            writeFn(out, item);
        if (!out)
            throw runtime_error("Failed while writing binary file: " + path);
    }

    template <typename T, typename ReadFn>
    static bool loadBinary(const string& path, vector<T>& outItems, ReadFn readFn)
    {
        ifstream in(path, ios::binary);
        if (!in)
        {
            cout << "[Info] Binary file not found (" << path << "). Keeping existing records.\n";
            return false;
        }
        vector<T> temp;
        try
        {
            size_t count = readVal<size_t>(in, "record count");
            if (count > 100000)
                throw runtime_error("Invalid record count in binary file.");
            for (size_t i = 0; i < count; ++i)
                temp.push_back(readFn(in));
        }
        catch (const exception&)
        {
            throw;
        }
        outItems = temp;
        return true;
    }

public:
    static void saveAllText(const HostelManager& mgr, const string& dir = "data")
    {
        filesystem::create_directories(dir);

        saveText(mgr.getHostels(), dir + "/hostels.txt", [](ofstream& o, const Hostel& h) {
            o << escapeText(h.getHostelId()) << "|" << escapeText(h.getHostelName()) << "|"
              << escapeText(h.getBlockName()) << "|" << escapeText(h.getAddress()) << "|"
              << h.getTotalFloors() << "\n";
        });

        saveText(mgr.getFloors(), dir + "/floors.txt", [](ofstream& o, const Floor& f) {
            o << escapeText(f.getFloorId()) << "|" << escapeText(f.getHostelId()) << "|"
              << f.getFloorNumber() << "|" << escapeText(f.getFloorName()) << "\n";
        });

        saveText(mgr.getRooms(), dir + "/rooms.txt", [](ofstream& o, const Room& r) {
            o << escapeText(r.getRoomId()) << "|" << escapeText(r.getHostelId()) << "|"
              << r.getFloorNumber() << "|" << r.getRoomNumber() << "|"
              << escapeText(r.getRoomType()) << "|" << r.getCapacity() << "|"
              << escapeText(r.getFacilities()) << "|" << escapeText(r.getStatus()) << "\n";
        });

        saveText(mgr.getStudents(), dir + "/students.txt", [](ofstream& o, const Student& s) {
            o << escapeText(s.getStudentId()) << "|" << escapeText(s.getName()) << "|"
              << escapeText(s.getDepartment()) << "|" << escapeText(s.getPhone()) << "|"
              << escapeText(s.getAddress()) << "|" << s.getYear() << "|"
              << escapeText(s.getGuardianName()) << "|" << escapeText(s.getGuardianPhone()) << "\n";
        });

        saveText(mgr.getAllocations(), dir + "/allocations.txt", [](ofstream& o, const Allocation& a) {
            o << escapeText(a.getAllocationId()) << "|" << escapeText(a.getStudentId()) << "|"
              << escapeText(a.getRoomId()) << "|" << escapeText(a.getAllocationDate()) << "|"
              << escapeText(a.getCheckInDate()) << "|" << escapeText(a.getCheckOutDate()) << "|"
              << escapeText(a.getStatus()) << "\n";
        });

        saveText(mgr.getFees(), dir + "/fees.txt", [](ofstream& o, const Fee& f) {
            o << fixed << setprecision(2)
              << escapeText(f.getFeeId()) << "|" << escapeText(f.getStudentId()) << "|"
              << escapeText(f.getBillingPeriod()) << "|" << escapeText(f.getDueDate()) << "|"
              << f.getAmount() << "|" << f.getConcession() << "\n";
        });

        saveText(mgr.getPayments(), dir + "/payments.txt", [](ofstream& o, const Payment& p) {
            o << fixed << setprecision(2)
              << escapeText(p.getPaymentId()) << "|" << escapeText(p.getFeeId()) << "|"
              << escapeText(p.getStudentId()) << "|" << escapeText(p.getPaymentDate()) << "|"
              << p.getAmountPaid() << "|" << escapeText(p.getPaymentMethod()) << "|"
              << escapeText(p.getStatus()) << "\n";
        });

        saveText(mgr.getComplaints(), dir + "/maintenance.txt", [](ofstream& o, const Maintenance& m) {
            o << fixed << setprecision(2)
              << escapeText(m.getComplaintId()) << "|" << escapeText(m.getRoomId()) << "|"
              << escapeText(m.getStudentId()) << "|" << escapeText(m.getCategory()) << "|"
              << escapeText(m.getDescription()) << "|" << escapeText(m.getComplaintDate()) << "|"
              << escapeText(m.getPriority()) << "|" << escapeText(m.getStatus()) << "|"
              << escapeText(m.getAssignedStaff()) << "|" << escapeText(m.getActionNotes()) << "|"
              << escapeText(m.getCompletionDate()) << "|" << m.getMaterialCost() << "\n";
        });
    }

    static bool loadAllText(HostelManager& mgr, const string& dir = "data")
    {
        vector<Hostel> h; vector<Floor> fl; vector<Room> r; vector<Student> s;
        vector<Allocation> a; vector<Fee> f; vector<Payment> p; vector<Maintenance> m;

        bool okH = loadText(dir + "/hostels.txt", h, [](const string& line) {
            auto v = splitPipe(line, 5);
            return Hostel(v[0], v[1], v[2], v[3], stoi(v[4]));
        });
        bool okFl = loadText(dir + "/floors.txt", fl, [](const string& line) {
            auto v = splitPipe(line, 4);
            return Floor(v[0], v[1], stoi(v[2]), v[3]);
        });
        bool okR = loadText(dir + "/rooms.txt", r, [](const string& line) {
            auto v = splitPipe(line, 8);
            return Room(v[0], v[1], stoi(v[2]), stoi(v[3]), v[4], stoi(v[5]), v[6], v[7]);
        });
        bool okS = loadText(dir + "/students.txt", s, [](const string& line) {
            auto v = splitPipe(line, 8);
            return Student(v[0], v[1], v[2], v[3], v[4], stoi(v[5]), v[6], v[7]);
        });
        bool okA = loadText(dir + "/allocations.txt", a, [](const string& line) {
            auto v = splitPipe(line, 7);
            return Allocation(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
        });
        bool okF = loadText(dir + "/fees.txt", f, [](const string& line) {
            auto v = splitPipe(line, 6);
            return Fee(v[0], v[1], v[2], v[3], stod(v[4]), stod(v[5]));
        });
        bool okP = loadText(dir + "/payments.txt", p, [](const string& line) {
            auto v = splitPipe(line, 7);
            return Payment(v[0], v[1], v[2], v[3], stod(v[4]), v[5], v[6]);
        });
        bool okM = loadText(dir + "/maintenance.txt", m, [](const string& line) {
            auto v = splitPipe(line, 12);
            return Maintenance(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7],
                               v[8], v[9], v[10], stod(v[11]));
        });

        if (okH) mgr.setHostels(h);
        if (okFl) mgr.setFloors(fl);
        if (okR) mgr.setRooms(r);
        if (okS) mgr.setStudents(s);
        if (okA) mgr.setAllocations(a);
        if (okF) mgr.setFees(f);
        if (okP) mgr.setPayments(p);
        if (okM) mgr.setComplaints(m);
        return okH || okFl || okR || okS || okA || okF || okP || okM;
    }

    static void saveAllBinary(const HostelManager& mgr, const string& dir = "data")
    {
        filesystem::create_directories(dir);

        saveBinary(mgr.getHostels(), dir + "/hostels.dat", [](ofstream& o, const Hostel& h) {
            writeStringBinary(o, h.getHostelId()); writeStringBinary(o, h.getHostelName());
            writeStringBinary(o, h.getBlockName()); writeStringBinary(o, h.getAddress());
            writeVal(o, h.getTotalFloors());
        });

        saveBinary(mgr.getFloors(), dir + "/floors.dat", [](ofstream& o, const Floor& f) {
            writeStringBinary(o, f.getFloorId()); writeStringBinary(o, f.getHostelId());
            writeVal(o, f.getFloorNumber()); writeStringBinary(o, f.getFloorName());
        });

        saveBinary(mgr.getRooms(), dir + "/rooms.dat", [](ofstream& o, const Room& r) {
            writeStringBinary(o, r.getRoomId()); writeStringBinary(o, r.getHostelId());
            writeVal(o, r.getFloorNumber()); writeVal(o, r.getRoomNumber());
            writeStringBinary(o, r.getRoomType()); writeVal(o, r.getCapacity());
            writeStringBinary(o, r.getFacilities()); writeStringBinary(o, r.getStatus());
        });

        saveBinary(mgr.getStudents(), dir + "/students.dat", [](ofstream& o, const Student& s) {
            writeStringBinary(o, s.getStudentId()); writeStringBinary(o, s.getName());
            writeStringBinary(o, s.getDepartment()); writeStringBinary(o, s.getPhone());
            writeStringBinary(o, s.getAddress()); writeVal(o, s.getYear());
            writeStringBinary(o, s.getGuardianName()); writeStringBinary(o, s.getGuardianPhone());
        });

        saveBinary(mgr.getAllocations(), dir + "/allocations.dat", [](ofstream& o, const Allocation& a) {
            writeStringBinary(o, a.getAllocationId()); writeStringBinary(o, a.getStudentId());
            writeStringBinary(o, a.getRoomId()); writeStringBinary(o, a.getAllocationDate());
            writeStringBinary(o, a.getCheckInDate()); writeStringBinary(o, a.getCheckOutDate());
            writeStringBinary(o, a.getStatus());
        });

        saveBinary(mgr.getFees(), dir + "/fees.dat", [](ofstream& o, const Fee& f) {
            writeStringBinary(o, f.getFeeId()); writeStringBinary(o, f.getStudentId());
            writeStringBinary(o, f.getBillingPeriod()); writeStringBinary(o, f.getDueDate());
            writeVal(o, f.getAmount()); writeVal(o, f.getConcession());
        });

        saveBinary(mgr.getPayments(), dir + "/payments.dat", [](ofstream& o, const Payment& p) {
            writeStringBinary(o, p.getPaymentId()); writeStringBinary(o, p.getFeeId());
            writeStringBinary(o, p.getStudentId()); writeStringBinary(o, p.getPaymentDate());
            writeVal(o, p.getAmountPaid()); writeStringBinary(o, p.getPaymentMethod());
            writeStringBinary(o, p.getStatus());
        });

        saveBinary(mgr.getComplaints(), dir + "/maintenance.dat", [](ofstream& o, const Maintenance& m) {
            writeStringBinary(o, m.getComplaintId()); writeStringBinary(o, m.getRoomId());
            writeStringBinary(o, m.getStudentId()); writeStringBinary(o, m.getCategory());
            writeStringBinary(o, m.getDescription()); writeStringBinary(o, m.getComplaintDate());
            writeStringBinary(o, m.getPriority()); writeStringBinary(o, m.getStatus());
            writeStringBinary(o, m.getAssignedStaff()); writeStringBinary(o, m.getActionNotes());
            writeStringBinary(o, m.getCompletionDate()); writeVal(o, m.getMaterialCost());
        });
    }

    static bool loadAllBinary(HostelManager& mgr, const string& dir = "data")
    {
        vector<Hostel> h; vector<Floor> fl; vector<Room> r; vector<Student> s;
        vector<Allocation> a; vector<Fee> f; vector<Payment> p; vector<Maintenance> m;

        bool okH = loadBinary(dir + "/hostels.dat", h, [](ifstream& in) {
            string id = readStringBinary(in), name = readStringBinary(in),
                   blk = readStringBinary(in), addr = readStringBinary(in);
            int floors = readVal<int>(in, "totalFloors");
            return Hostel(id, name, blk, addr, floors);
        });
        bool okFl = loadBinary(dir + "/floors.dat", fl, [](ifstream& in) {
            string fId = readStringBinary(in), hId = readStringBinary(in);
            int fNum = readVal<int>(in, "floorNumber");
            string fName = readStringBinary(in);
            return Floor(fId, hId, fNum, fName);
        });
        bool okR = loadBinary(dir + "/rooms.dat", r, [](ifstream& in) {
            string rId = readStringBinary(in), hId = readStringBinary(in);
            int fl = readVal<int>(in, "floor"), num = readVal<int>(in, "roomNumber");
            string type = readStringBinary(in);
            int cap = readVal<int>(in, "capacity");
            string fac = readStringBinary(in), st = readStringBinary(in);
            return Room(rId, hId, fl, num, type, cap, fac, st);
        });
        bool okS = loadBinary(dir + "/students.dat", s, [](ifstream& in) {
            string id = readStringBinary(in), name = readStringBinary(in),
                   dept = readStringBinary(in), ph = readStringBinary(in),
                   addr = readStringBinary(in);
            int yr = readVal<int>(in, "year");
            string gName = readStringBinary(in), gPh = readStringBinary(in);
            return Student(id, name, dept, ph, addr, yr, gName, gPh);
        });
        bool okA = loadBinary(dir + "/allocations.dat", a, [](ifstream& in) {
            string aId = readStringBinary(in), sId = readStringBinary(in),
                   rId = readStringBinary(in), aDate = readStringBinary(in),
                   inDate = readStringBinary(in), outDate = readStringBinary(in),
                   st = readStringBinary(in);
            return Allocation(aId, sId, rId, aDate, inDate, outDate, st);
        });
        bool okF = loadBinary(dir + "/fees.dat", f, [](ifstream& in) {
            string fId = readStringBinary(in), sId = readStringBinary(in),
                   per = readStringBinary(in), due = readStringBinary(in);
            double amt = readVal<double>(in, "amount"), disc = readVal<double>(in, "concession");
            return Fee(fId, sId, per, due, amt, disc);
        });
        bool okP = loadBinary(dir + "/payments.dat", p, [](ifstream& in) {
            string pId = readStringBinary(in), fId = readStringBinary(in),
                   sId = readStringBinary(in), dt = readStringBinary(in);
            double amt = readVal<double>(in, "amountPaid");
            string meth = readStringBinary(in), st = readStringBinary(in);
            return Payment(pId, fId, sId, dt, amt, meth, st);
        });
        bool okM = loadBinary(dir + "/maintenance.dat", m, [](ifstream& in) {
            string cId = readStringBinary(in), rId = readStringBinary(in),
                   sId = readStringBinary(in), cat = readStringBinary(in),
                   desc = readStringBinary(in), dt = readStringBinary(in),
                   pr = readStringBinary(in), st = readStringBinary(in),
                   staff = readStringBinary(in), notes = readStringBinary(in),
                   comp = readStringBinary(in);
            double cost = readVal<double>(in, "materialCost");
            return Maintenance(cId, rId, sId, cat, desc, dt, pr, st, staff, notes, comp, cost);
        });

        if (okH) mgr.setHostels(h);
        if (okFl) mgr.setFloors(fl);
        if (okR) mgr.setRooms(r);
        if (okS) mgr.setStudents(s);
        if (okA) mgr.setAllocations(a);
        if (okF) mgr.setFees(f);
        if (okP) mgr.setPayments(p);
        if (okM) mgr.setComplaints(m);
        return okH || okFl || okR || okS || okA || okF || okP || okM;
    }
};

#endif
