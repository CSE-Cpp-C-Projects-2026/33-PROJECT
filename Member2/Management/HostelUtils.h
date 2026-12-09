#pragma once
#include <cctype>
#include <iostream>
#include <string>
#include "../DataDesign/Models.h"
using namespace std;

inline const string MAINTENANCE_CATEGORIES[5] = { "Electrical", "Plumbing", "Furniture", "Cleaning", "Internet" };

inline string trimString(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}
inline bool isBlankString(const string& s) { return trimString(s).empty(); }
inline bool isValidPhoneDigits(const string& p) {
    if (p.size() != 10) return false;
    for (char c : p) if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}

template <typename T>
void printRecordSummary(const T& item) { cout << "[Record] " << item << "\n"; }
template <>
inline void printRecordSummary<Fee>(const Fee& fee) { printFeeAuditSummary(fee); }

struct RoomSnapshot { string roomId; int occupied = 0, capacity = 0; };
class DynamicRoomSnapshotArray {
    RoomSnapshot* data = nullptr; size_t size = 0;
public:
    explicit DynamicRoomSnapshotArray(size_t n) : size(n) { if (n > 0) data = new RoomSnapshot[n]; }
    ~DynamicRoomSnapshotArray() { delete[] data; }
    DynamicRoomSnapshotArray(const DynamicRoomSnapshotArray&) = delete;
    DynamicRoomSnapshotArray& operator=(const DynamicRoomSnapshotArray&) = delete;
    RoomSnapshot* begin() { return data; }
    RoomSnapshot* end() { return data + size; }
};
