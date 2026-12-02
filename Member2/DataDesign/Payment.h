
#ifndef PAYMENT_H
#define PAYMENT_H

#include <iostream>
#include <string>
using namespace std;

class Payment
{
private:
    string paymentId;
    string feeId;
    string studentId;
    string paymentDate;
    double amountPaid;
    string paymentMethod;
    string status;

public:

    // Default constructor
    Payment()
    {
        paymentId = "";
        feeId = "";
        studentId = "";
        paymentDate = "";
        amountPaid = 0;
        paymentMethod = "";
        status = "Pending";
    }

    // Parameterized constructor
    Payment(string pId, string fId, string sId,
            string date, double amount,
            string method, string paymentStatus)
    {
        paymentId = pId;
        feeId = fId;
        studentId = sId;
        paymentDate = date;
        amountPaid = amount;
        paymentMethod = method;
        status = paymentStatus;
    }

    // Validate payment details
    bool isValid() const
    {
        if (paymentId.empty() || feeId.empty() ||
            studentId.empty() || paymentDate.empty() ||
            paymentMethod.empty())
        {
            return false;
        }

        if (amountPaid <= 0)
        {
            return false;
        }

        if (status != "Pending" &&
            status != "Completed" &&
            status != "Failed")
        {
            return false;
        }

        return true;
    }

    // Display payment details
    void displayPayment() const
    {
        cout << "\n----- PAYMENT DETAILS -----\n";
        cout << "Payment ID: " << paymentId << endl;
        cout << "Fee ID: " << feeId << endl;
        cout << "Student ID: " << studentId << endl;
        cout << "Payment Date: " << paymentDate << endl;
        cout << "Amount Paid: Rs." << amountPaid << endl;
        cout << "Payment Method: " << paymentMethod << endl;
        cout << "Status: " << status << endl;
    }

    string getPaymentId() const
    {
        return paymentId;
    }

    string getFeeId() const
    {
        return feeId;
    }

    double getAmountPaid() const
    {
        return amountPaid;
    }
};

#endif
