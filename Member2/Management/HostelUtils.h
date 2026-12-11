#ifndef HOSTEL_UTILS_H
#define HOSTEL_UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include "../DataDesign/Fee.h"

using namespace std;

// Constants for project rules and fixed-size reporting arrays
const int MAX_REPORT_FLOORS = 10;
const int ROOM_STATUS_BUCKETS = 3; // 0: Available, 1: Occupied, 2: Maintenance
const int PRIORITY_BUCKETS = 3;    // 0: High, 1: Normal, 2: Low

// 1D array of standard maintenance categories
const string MAINTENANCE_CATEGORIES[5] = {
    "Electrical", "Plumbing", "Carpentry", "Cleaning", "Internet"
};

// Structure for payment receipt details
struct ReceiptData
{
    string paymentId;
    string feeId;
    string studentId;
    string paymentDate;
    double amountPaid;
    string paymentMethod;
    string status;
    double remainingBalance;
};

// Structure for block-wise hostel summary
struct BlockSummary
{
    string hostelId;
    string hostelName;
    string blockName;
    int totalRooms;
    int totalCapacity;
    int occupiedBeds;
    int maintenanceRooms;
};

// Structure for dynamic room snapshot (used with dynamic memory & pointer arithmetic)
struct RoomSnapshot
{
    string roomId;
    int occupied;
    int capacity;
};

// Inline helper function to compute occupancy percentage safely
inline double calculateOccupancyPercentage(int occupied, int capacity)
{
    if (capacity <= 0)
        return 0.0;
    return (static_cast<double>(occupied) / static_cast<double>(capacity)) * 100.0;
}

// String processing: trim leading and trailing whitespace
inline string trimString(const string& text)
{
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos)
        return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Validate date string in YYYY-MM-DD format
inline bool isValidDate(const string& date)
{
    if (date.length() != 10)
        return false;

    if (date[4] != '-' || date[7] != '-')
        return false;

    for (size_t i = 0; i < date.length(); ++i)
    {
        if (i == 4 || i == 7)
            continue;
        if (!isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (year < 2000 || year > 2100)
        return false;
    if (month < 1 || month > 12)
        return false;

    int daysInMonth[12] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (day < 1 || day > daysInMonth[month - 1])
        return false;

    return true;
}

// Function template to count items matching a predicate
template <typename T, typename Predicate>
int countRecordsIf(const vector<T>& records, Predicate pred)
{
    int total = 0;
    for (typename vector<T>::const_iterator it = records.begin(); it != records.end(); ++it)
    {
        if (pred(*it))
            total++;
    }
    return total;
}

// Class template for formatting summary lines
template <typename T>
class SummaryPrinter
{
public:
    static void printHeader(const string& title)
    {
        cout << "\n===== " << title << " =====\n";
    }

    static void printItem(const T& item)
    {
        cout << item << endl;
    }
};

// Template specialization for Fee records using the friend audit summary
template <>
class SummaryPrinter<Fee>
{
public:
    static void printHeader(const string& title)
    {
        cout << "\n===== FEE AUDIT: " << title << " =====\n";
    }

    static void printItem(const Fee& fee)
    {
        printFeeAuditSummary(fee);
    }
};

// Dynamic memory wrapper demonstrating new[], pointer arithmetic, and delete[]
class DynamicRoomSnapshotArray
{
private:
    RoomSnapshot* data;
    size_t count;

public:
    explicit DynamicRoomSnapshotArray(size_t size) : data(nullptr), count(size)
    {
        if (count > 0)
            data = new RoomSnapshot[count];
    }

    // Disable shallow copy to prevent double free
    DynamicRoomSnapshotArray(const DynamicRoomSnapshotArray&) = delete;
    DynamicRoomSnapshotArray& operator=(const DynamicRoomSnapshotArray&) = delete;

    ~DynamicRoomSnapshotArray()
    {
        delete[] data;
        data = nullptr;
    }

    size_t size() const { return count; }

    RoomSnapshot* beginPtr() { return data; }
    const RoomSnapshot* beginPtr() const { return data; }

    void setAt(size_t index, const RoomSnapshot& value)
    {
        if (index < count)
        {
            *(data + index) = value; // Pointer arithmetic
        }
    }
};

#endif
