#pragma once
#include <filesystem>
#include <fstream>
#include <sstream>
#include "HostelManager.h"
using namespace std;

class FileManager {
    template <typename T, typename W> static void save_t(const vector<T>& v, const string& p, W w) {
        ofstream o(p); if (!o) throw runtime_error("Cannot open " + p);
        for (const auto& x : v) w(o, x);
    }
    template <typename T, typename R> static bool load_t(const string& p, vector<T>& v, R r) {
        ifstream i(p); if (!i) { cout << "[Info] Missing " << p << "\n"; return false; }
        vector<T> tmp; string ln;
        try { while (getline(i, ln)) if (!trim_str(ln).empty()) tmp.push_back(r(ln)); }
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
    static void save_all_text(const HostelManager& m, const string& d = "data") {
        filesystem::create_directories(d);
        save_t(m.get_hostels(), d + "/hostels.txt", [](ofstream& o, const Hostel& x) { o << x.get_hostel_id() << "|" << x.get_hostel_name() << "|" << x.get_block_name() << "|" << x.get_address() << "|" << x.get_total_floors() << "\n"; });
        save_t(m.get_rooms(), d + "/rooms.txt", [](ofstream& o, const Room& x) { o << x.get_room_id() << "|" << x.get_hostel_id() << "|" << x.get_floor_number() << "|" << x.get_room_number() << "|" << x.get_room_type() << "|" << x.get_capacity() << "|" << x.get_facilities() << "|" << x.get_status() << "\n"; });
        save_t(m.get_students(), d + "/students.txt", [](ofstream& o, const Student& x) { o << x.get_student_id() << "|" << x.get_name() << "|" << x.get_department() << "|" << x.get_phone() << "|" << x.get_address() << "|" << x.get_year() << "|" << x.get_guardian_name() << "|" << x.get_guardian_phone() << "\n"; });
        save_t(m.get_allocations(), d + "/allocations.txt", [](ofstream& o, const Allocation& x) { o << x.get_allocation_id() << "|" << x.get_student_id() << "|" << x.get_room_id() << "|" << x.get_alloc_date() << "|" << x.get_checkin_date() << "|" << x.get_checkout_date() << "|" << x.get_status() << "\n"; });
        save_t(m.get_fees(), d + "/fees.txt", [](ofstream& o, const Fee& x) { o << x.get_fee_id() << "|" << x.get_student_id() << "|" << x.get_billing_period() << "|" << x.get_due_date() << "|" << x.get_amount() << "|" << x.get_concession() << "\n"; });
        save_t(m.get_payments(), d + "/payments.txt", [](ofstream& o, const Payment& x) { o << x.get_payment_id() << "|" << x.get_fee_id() << "|" << x.get_student_id() << "|" << x.get_pay_date() << "|" << x.get_paid_amount() << "|" << x.get_pay_method() << "|" << x.get_status() << "\n"; });
        save_t(m.get_complaints(), d + "/maintenance.txt", [](ofstream& o, const Maintenance& x) { o << x.get_complaint_id() << "|" << x.get_room_id() << "|" << x.get_student_id() << "|" << x.get_category() << "|" << x.get_description() << "|" << x.get_comp_date() << "|" << x.get_priority() << "|" << x.get_status() << "\n"; });
    }
    static bool load_all_text(HostelManager& m, const string& d = "data") {
        vector<Hostel> h; vector<Room> r; vector<Student> s; vector<Allocation> a; vector<Fee> f; vector<Payment> p; vector<Maintenance> c;
        bool ok = load_t(d + "/hostels.txt", h, [](const string& l) { auto v = split(l); return Hostel(v[0], v[1], v[2], v[3], stoi(v[4])); });
        ok |= load_t(d + "/rooms.txt", r, [](const string& l) { auto v = split(l); return Room(v[0], v[1], stoi(v[2]), stoi(v[3]), v[4], stoi(v[5]), v[6], v[7]); });
        ok |= load_t(d + "/students.txt", s, [](const string& l) { auto v = split(l); return Student(v[0], v[1], v[2], v[3], v[4], stoi(v[5]), v[6], v[7]); });
        ok |= load_t(d + "/allocations.txt", a, [](const string& l) { auto v = split(l); return Allocation(v[0], v[1], v[2], v[3], v[4], v[5], v[6]); });
        ok |= load_t(d + "/fees.txt", f, [](const string& l) { auto v = split(l); return Fee(v[0], v[1], v[2], v[3], stod(v[4]), stod(v[5])); });
        ok |= load_t(d + "/payments.txt", p, [](const string& l) { auto v = split(l); return Payment(v[0], v[1], v[2], v[3], stod(v[4]), v[5], v[6]); });
        ok |= load_t(d + "/maintenance.txt", c, [](const string& l) { auto v = split(l); return Maintenance(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]); });
        if (ok) m.set_data(move(h), move(r), move(s), move(a), move(f), move(p), move(c));
        return ok;
    }
};
