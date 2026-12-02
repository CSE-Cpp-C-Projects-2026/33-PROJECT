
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
    {
        feeId = "";
        studentId = "";
        billingPeriod = "";
        dueDate = "";
        amount = 0;
        concession = 0;
    }

    // Parameterized constructor
    Fee(string fId, string sId, string period,
        string date, double amt, double discount)
    {
        feeId = fId;
        studentId = sId;
        billingPeriod = period;
        dueDate = date;
        amount = amt;
        concession = discount;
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

    string getFeeId() const
    {
        return feeId;
    }

    string getStudentId() const
    {
        return studentId;
    }
};

#endif
