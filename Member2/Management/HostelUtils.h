#pragma once
#include <cctype>
#include <iostream>
#include <string>
#include "../DataDesign/Models.h"
using namespace std;

inline const string CATEGORY_LIST[5] = { "Electrical", "Plumbing", "Furniture", "Cleaning", "Internet" };
inline string trim_str(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}
inline bool is_blank_str(const string& s) { return trim_str(s).empty(); }
inline bool is_valid_phone_10(const string& p) {
    if (p.size() != 10) return false;
    for (char c : p) if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}
template <typename T> void print_summary(const T& item) { cout << "[Record] " << item << "\n"; }
template <> inline void print_summary<Fee>(const Fee& fee) { print_fee_audit(fee); }

struct RoomSnap { string room_id; int occupied = 0, capacity = 0; };
class RoomSnapArray {
    RoomSnap* data = nullptr; size_t count = 0;
public:
    explicit RoomSnapArray(size_t n) : count(n) { if (n > 0) data = new RoomSnap[n]; }
    ~RoomSnapArray() { delete[] data; }
    RoomSnap* begin() { return data; }
    RoomSnap* end() { return data + count; }
};
