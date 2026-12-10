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

typedef bool (*FilterFn)(const Maintenance&);
inline bool is_high_priority(const Maintenance& m) { return m.get_priority() == "High"; }

class HostelManager {
    vector<Student> student_list; vector<Hostel> hostel_list; vector<Room> room_list;
    vector<Allocation> alloc_list; vector<Fee> fee_list; vector<Payment> pay_list;
    vector<Maintenance> comp_list; vector<MaintenanceStaff> staff_list;
    set<string> student_ids, room_ids; queue<string> pending_queue;
    stack<string> action_stack; list<string> log_list; map<string, double> balance_map;
    static inline int total_ops = 0;

    void log_op(const string& s) { ++total_ops; action_stack.push(s); log_list.push_back(s); }
    template <typename T, typename G> static T* find_id(vector<T>& v, const string& id, G g) {
        auto it = find_if(v.begin(), v.end(), [&](const T& x) { return g(x) == id; });
        return it != v.end() ? &(*it) : nullptr;
    }
    int occupied_beds(const string& rid) const {
        return static_cast<int>(count_if(alloc_list.begin(), alloc_list.end(),
            [&](const Allocation& a) { return a.get_room_id() == rid && a.get_status() == "Active"; }));
    }
    void sync_room(const string& rid) {
        Room* r = find_id(room_list, rid, [](const Room& x) { return x.get_room_id(); });
        if (r && r->get_status() != "Maintenance") r->set_status(occupied_beds(rid) >= r->get_capacity() ? "Occupied" : "Available");
    }
    int count_pending_rec(size_t i) const { return i >= comp_list.size() ? 0 : (comp_list[i].get_status() != "Completed") + count_pending_rec(i + 1); }
public:
    HostelManager() { staff_list.emplace_back("STF01", "Kumar", "9876500001", "Electrical", true); }
    void add_hostel(const Hostel& h) {
        if (is_blank_str(h.get_hostel_id()) || is_blank_str(h.get_hostel_name()) || h.get_total_floors() <= 0) throw invalid_argument("Invalid hostel.");
        if (find_id(hostel_list, h.get_hostel_id(), [](const Hostel& x) { return x.get_hostel_id(); })) throw invalid_argument("Duplicate Hostel ID.");
        hostel_list.push_back(h); log_op("Hostel " + h.get_hostel_id());
    }
    void add_room(const Room& r) {
        if (is_blank_str(r.get_room_id()) || r.get_capacity() <= 0 || room_ids.count(r.get_room_id())) throw invalid_argument("Invalid or duplicate room.");
        Hostel* h = find_id(hostel_list, r.get_hostel_id(), [](const Hostel& x) { return x.get_hostel_id(); });
        if (!h || r.get_floor_number() < 1 || r.get_floor_number() > h->get_total_floors()) throw invalid_argument("Invalid hostel or floor.");
        room_list.push_back(r); room_ids.insert(r.get_room_id()); log_op("Room " + r.get_room_id());
    }
    void add_student(const Student& s) {
        if (is_blank_str(s.get_student_id()) || is_blank_str(s.get_name()) || !is_valid_phone_10(s.get_phone()) || s.get_year() < 1 || s.get_year() > 4)
            throw invalid_argument("Invalid student.");
        if (student_ids.count(s.get_student_id())) throw invalid_argument("Duplicate Student ID.");
        student_list.push_back(s); student_ids.insert(s.get_student_id()); log_op("Student " + s.get_student_id());
    }
    void add_allocation(const Allocation& a) {
        if (!student_ids.count(a.get_student_id())) throw invalid_argument("Unknown Student.");
        Room* r = find_id(room_list, a.get_room_id(), [](const Room& x) { return x.get_room_id(); });
        if (!r || r->get_status() == "Maintenance") throw invalid_argument("Room unavailable.");
        if (a.get_status() == "Active" && occupied_beds(r->get_room_id()) >= r->get_capacity()) throw invalid_argument("Room full.");
        alloc_list.push_back(a); sync_room(r->get_room_id()); log_op("Alloc " + a.get_allocation_id());
    }
    void check_in(const string& aid, const string& dt) {
        Allocation* a = find_id(alloc_list, aid, [](const Allocation& x) { return x.get_allocation_id(); });
        Room* r = a ? find_id(room_list, a->get_room_id(), [](const Room& x) { return x.get_room_id(); }) : nullptr;
        if (!a || !r || a->get_status() != "Pending" || occupied_beds(r->get_room_id()) >= r->get_capacity()) throw invalid_argument("Check-in failed.");
        a->set_status("Active"); a->set_checkin_date(dt); sync_room(r->get_room_id());
    }
    void check_out(const string& aid, const string& dt) {
        Allocation* a = find_id(alloc_list, aid, [](const Allocation& x) { return x.get_allocation_id(); });
        if (!a || a->get_status() != "Active") throw invalid_argument("Check-out failed.");
        a->set_status("Completed"); a->set_checkout_date(dt); sync_room(a->get_room_id());
    }
    void transfer_room(const string& sid, const string& new_rid, const string& dt, const string& new_aid) {
        for (auto& a : alloc_list) if (a.get_student_id() == sid && a.get_status() == "Active") { a.set_status("Transferred"); a.set_checkout_date(dt); sync_room(a.get_room_id()); }
        add_allocation(Allocation(new_aid, sid, new_rid, dt, dt, "", "Active"));
    }
    void add_fee(const Fee& f) {
        if (!student_ids.count(f.get_student_id()) || f.get_amount() < 0 || f.get_concession() < 0 || f.get_concession() > f.get_amount()) throw invalid_argument("Invalid fee.");
        fee_list.push_back(f); balance_map[f.get_student_id()] += f.get_payable();
    }
    double fee_balance(const string& fid) const {
        const Fee* f = find_id(const_cast<vector<Fee>&>(fee_list), fid, [](const Fee& x) { return x.get_fee_id(); });
        if (!f) return 0.0;
        double paid = 0.0; for (const auto& p : pay_list) if (p.get_fee_id() == fid && p.get_status() == "Completed") paid += p.get_paid_amount();
        return max(0.0, f->get_payable() - paid);
    }
    void add_payment(const Payment& p) {
        double bal = fee_balance(p.get_fee_id());
        if (p.get_paid_amount() <= 0 || bal <= 0.0 || p.get_paid_amount() > bal) throw invalid_argument("Invalid payment.");
        pay_list.push_back(p); balance_map[p.get_student_id()] = max(0.0, balance_map[p.get_student_id()] - p.get_paid_amount());
        cout << "Receipt: " << p.get_payment_id() << " | Paid: Rs." << p.get_paid_amount() << " | Bal: Rs." << fee_balance(p.get_fee_id()) << "\n";
    }
    void add_complaint(const Maintenance& m) {
        if (!room_ids.count(m.get_room_id()) || !student_ids.count(m.get_student_id()) || is_blank_str(m.get_description())) throw invalid_argument("Invalid complaint.");
        comp_list.push_back(m); if (m.get_status() == "Pending") pending_queue.push(m.get_complaint_id());
    }
    void show_summary() const {
        int number_of_rooms = static_cast<int>(room_list.size());
        cout << "Hostels: " << hostel_list.size() << " | Rooms: " << number_of_rooms << " | Students: " << student_list.size() << " | Open Maint: " << count_pending_rec(0) << "\n";
        RoomSnapArray snaps(room_list.size()); size_t idx = 0;
        for (RoomSnap* p = snaps.begin(); p != snaps.end(); ++p, ++idx) { p->room_id = room_list[idx].get_room_id(); p->occupied = occupied_beds(p->room_id); p->capacity = room_list[idx].get_capacity(); }
    }
    void show_people() const {
        vector<const Person*> dir; for (const auto& s : student_list) dir.push_back(&s); for (const auto& st : staff_list) dir.push_back(&st);
        for (const Person* p : dir) p->show_profile();
    }
    const vector<Hostel>& get_hostels() const { return hostel_list; }
    const vector<Room>& get_rooms() const { return room_list; }
    const vector<Student>& get_students() const { return student_list; }
    const vector<Allocation>& get_allocations() const { return alloc_list; }
    const vector<Fee>& get_fees() const { return fee_list; }
    const vector<Payment>& get_payments() const { return pay_list; }
    const vector<Maintenance>& get_complaints() const { return comp_list; }
    void set_data(vector<Hostel> h, vector<Room> r, vector<Student> s, vector<Allocation> a, vector<Fee> f, vector<Payment> p, vector<Maintenance> m) {
        hostel_list = move(h); room_list = move(r); student_list = move(s); alloc_list = move(a); fee_list = move(f); pay_list = move(p); comp_list = move(m);
        student_ids.clear(); for (const auto& x : student_list) student_ids.insert(x.get_student_id());
        room_ids.clear(); for (const auto& x : room_list) { room_ids.insert(x.get_room_id()); sync_room(x.get_room_id()); }
    }
};
