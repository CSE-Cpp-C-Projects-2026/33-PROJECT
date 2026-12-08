#ifndef FEE_H
#define FEE_H

#include <iostream>
#include <string>
using namespace std;

class Fee
{
private:
    string feeId;
    string studentId;
    string billingPeriod;
    string dueDate;
    double amount;
    double concession;

public:
    // Default constructor
    Fee()
        : feeId(""), studentId(""), billingPeriod(""),
          dueDate(""), amount(0.0), concession(0.0)
    {
    }

    // Parameterized constructor
    Fee(string fId, string sId, string period,
        string date, double amt, double discount)
        : feeId(fId), studentId(sId), billingPeriod(period),
          dueDate(date), amount(amt), concession(discount)
    {
    }

    // Calculate payable amount
    double calculatePayable() const
    {
        return amount - concession;
    }

    // Validate fee details
    bool isValid() const
    {
        if (feeId.empty() || studentId.empty() ||
            billingPeriod.empty() || dueDate.empty())
        {
            return false;
        }

        if (amount <= 0 || concession < 0 ||
            concession > amount)
        {
            return false;
        }

        return true;
    }

    // Display fee details
    void displayFee() const
    {
        cout << "\n----- FEE DETAILS -----\n";
        cout << "Fee ID: " << feeId << endl;
        cout << "Student ID: " << studentId << endl;
        cout << "Billing Period: " << billingPeriod << endl;
        cout << "Due Date: " << dueDate << endl;
        cout << "Total Amount: Rs." << amount << endl;
        cout << "Concession: Rs." << concession << endl;
        cout << "Payable Amount: Rs."
             << calculatePayable() << endl;
    }

    // Getters
    string getFeeId() const { return feeId; }
    string getStudentId() const { return studentId; }
    string getBillingPeriod() const { return billingPeriod; }
    string getDueDate() const { return dueDate; }
    double getAmount() const { return amount; }
    double getConcession() const { return concession; }

    // Setters
    void setBillingPeriod(const string& period) { this->billingPeriod = period; }
    void setDueDate(const string& date) { this->dueDate = date; }
    void setAmount(double amt) { this->amount = amt; }
    void setConcession(double disc) { this->concession = disc; }

    // Operator overloading: compare payable amounts and IDs
    bool operator>(const Fee& other) const
    {
        return this->calculatePayable() > other.calculatePayable();
    }

    bool operator==(const Fee& other) const
    {
        return this->feeId == other.feeId;
    }

    // Friend function for controlled access to private financial fields
    friend void printFeeAuditSummary(const Fee& fee);
    friend ostream& operator<<(ostream& os, const Fee& fee);
};

inline void printFeeAuditSummary(const Fee& fee)
{
    double discountPct = (fee.amount > 0.0)
        ? (fee.concession / fee.amount) * 100.0
        : 0.0;

    cout << "[Audit] Fee " << fee.feeId
         << " | Student: " << fee.studentId
         << " | Gross: Rs." << fee.amount
         << " | Concession: Rs." << fee.concession
         << " (" << discountPct << "%)"
         << " | Net Payable: Rs." << fee.calculatePayable()
         << endl;
}

inline ostream& operator<<(ostream& os, const Fee& fee)
{
    os << fee.feeId << " (" << fee.studentId
       << ", Period: " << fee.billingPeriod
       << ", Due: " << fee.dueDate
       << ", Payable: Rs." << fee.calculatePayable() << ")";
    return os;
}

#endif
