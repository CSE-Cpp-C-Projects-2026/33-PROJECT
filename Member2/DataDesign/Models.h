#pragma once
#include <iostream>
#include <string>
using namespace std;

class Person {
protected:
    string person_id, full_name, phone_number;
    static inline int total_people = 0;
public:
    Person() { ++total_people; }
    Person(string id, string name, string phone) : person_id(id), full_name(name), phone_number(phone) { ++total_people; }
    virtual ~Person() = default;
    virtual void show_profile() const { cout << "ID: " << person_id << " | Name: " << full_name << "\n"; }
    string get_id() const { return person_id; }
    string get_name() const { return full_name; }
    string get_phone() const { return phone_number; }
    static int get_total_people() { return total_people; }
};

class Student : public Person {
    string department_name, home_address, guardian_name, guardian_phone;
    int study_year = 1;
public:
    Student() = default;
    Student(string id, string n, string dept, string p, string addr, int y, string gn, string gp)
        : Person(id, n, p), department_name(dept), home_address(addr), guardian_name(gn), guardian_phone(gp), study_year(y) {}
    string get_student_id() const { return person_id; }
    string get_department() const { return department_name; }
    string get_address() const { return home_address; }
    int get_year() const { return study_year; }
    string get_guardian_name() const { return guardian_name; }
    string get_guardian_phone() const { return guardian_phone; }
    void show_profile() const override { cout << "[Student] " << person_id << " | " << full_name << " | " << department_name << " Yr " << study_year << "\n"; }
    bool operator==(const Student& o) const { return person_id == o.person_id; }
};

class MaintenanceStaff : public Person {
    string work_type; bool is_free = true;
public:
    MaintenanceStaff(string id, string n, string p, string wt, bool free) : Person(id, n, p), work_type(wt), is_free(free) {}
    void show_profile() const override { cout << "[Staff] " << person_id << " | " << full_name << " | " << work_type << "\n"; }
};

class Hostel {
    string hostel_id, hostel_name, block_name, hostel_address; int number_of_floors = 1;
public:
    Hostel() = default;
    Hostel(string id, string n, string b, string a, int f) : hostel_id(id), hostel_name(n), block_name(b), hostel_address(a), number_of_floors(f) {}
    string get_hostel_id() const { return hostel_id; }
    string get_hostel_name() const { return hostel_name; }
    string get_block_name() const { return block_name; }
    string get_address() const { return hostel_address; }
    int get_total_floors() const { return number_of_floors; }
};

class Room {
    string room_id, hostel_id, room_type, room_facilities, room_status = "Available";
    int floor_number = 1, room_number = 1, room_capacity = 1;
public:
    Room() = default;
    Room(string rid, string hid, int fl, int num, string rt, int cap, string fac, string st)
        : room_id(rid), hostel_id(hid), room_type(rt), room_facilities(fac), room_status(st), floor_number(fl), room_number(num), room_capacity(cap) {}
    string get_room_id() const { return room_id; }
    string get_hostel_id() const { return hostel_id; }
    int get_floor_number() const { return floor_number; }
    int get_room_number() const { return room_number; }
    string get_room_type() const { return room_type; }
    int get_capacity() const { return room_capacity; }
    string get_facilities() const { return room_facilities; }
    string get_status() const { return room_status; }
    void set_status(const string& s) { room_status = s; }
    bool operator<(const Room& o) const { return room_id < o.room_id; }
};

class Allocation {
    string allocation_id, student_id, room_id, alloc_date, checkin_date, checkout_date, alloc_status = "Pending";
public:
    Allocation() = default;
    Allocation(string aid, string sid, string rid, string ad, string ci, string co, string st)
        : allocation_id(aid), student_id(sid), room_id(rid), alloc_date(ad), checkin_date(ci), checkout_date(co), alloc_status(st) {}
    string get_allocation_id() const { return allocation_id; }
    string get_student_id() const { return student_id; }
    string get_room_id() const { return room_id; }
    string get_alloc_date() const { return alloc_date; }
    string get_checkin_date() const { return checkin_date; }
    string get_checkout_date() const { return checkout_date; }
    string get_status() const { return alloc_status; }
    void set_checkin_date(const string& d) { checkin_date = d; }
    void set_checkout_date(const string& d) { checkout_date = d; }
    void set_status(const string& s) { alloc_status = s; }
};

class Fee {
    string fee_id, student_id, billing_period, due_date; double fee_amount = 0.0, concession_amount = 0.0;
public:
    Fee() = default;
    Fee(string fid, string sid, string bp, string dd, double amt, double conc)
        : fee_id(fid), student_id(sid), billing_period(bp), due_date(dd), fee_amount(amt), concession_amount(conc) {}
    string get_fee_id() const { return fee_id; }
    string get_student_id() const { return student_id; }
    string get_billing_period() const { return billing_period; }
    string get_due_date() const { return due_date; }
    double get_amount() const { return fee_amount; }
    double get_concession() const { return concession_amount; }
    double get_payable() const { return fee_amount - concession_amount; }
    bool operator>(const Fee& o) const { return get_payable() > o.get_payable(); }
    friend void print_fee_audit(const Fee& f) { cout << "[Audit] " << f.fee_id << " Net: Rs." << f.get_payable() << "\n"; }
    friend ostream& operator<<(ostream& os, const Fee& f) { return os << f.fee_id << " (" << f.student_id << ") Rs." << f.get_payable(); }
};

class Payment {
    string payment_id, fee_id, student_id, pay_date, pay_method, pay_status; double paid_amount = 0.0;
public:
    Payment() = default;
    Payment(string pid, string fid, string sid, string pd, double amt, string pm, string st)
        : payment_id(pid), fee_id(fid), student_id(sid), pay_date(pd), pay_method(pm), pay_status(st), paid_amount(amt) {}
    string get_payment_id() const { return payment_id; }
    string get_fee_id() const { return fee_id; }
    string get_student_id() const { return student_id; }
    string get_pay_date() const { return pay_date; }
    double get_paid_amount() const { return paid_amount; }
    string get_pay_method() const { return pay_method; }
    string get_status() const { return pay_status; }
};

class Maintenance {
    string complaint_id, room_id, student_id, category, description, comp_date, priority, status = "Pending", staff_name, notes, done_date;
    double material_cost = 0.0;
public:
    Maintenance() = default;
    Maintenance(string cid, string rid, string sid, string cat, string desc, string cd, string pr, string st)
        : complaint_id(cid), room_id(rid), student_id(sid), category(cat), description(desc), comp_date(cd), priority(pr), status(st) {}
    string get_complaint_id() const { return complaint_id; }
    string get_room_id() const { return room_id; }
    string get_student_id() const { return student_id; }
    string get_category() const { return category; }
    string get_description() const { return description; }
    string get_comp_date() const { return comp_date; }
    string get_priority() const { return priority; }
    string get_status() const { return status; }
    void set_status(const string& s) { status = s; }
    void set_staff(const string& s) { staff_name = s; }
    void set_notes(const string& s) { notes = s; }
    void set_done_date(const string& d) { done_date = d; }
    void set_cost(double c) { material_cost = c; }
};
