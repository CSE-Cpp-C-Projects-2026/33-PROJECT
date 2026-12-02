
#include "../DataDesign/Payment.h"

int main()
{
    Payment p1(
        "P101",
        "F101",
        "S101",
        "2026-12-05",
        4000,
        "UPI",
        "Completed"
    );

    if (p1.isValid())
    {
        cout << "\nPayment details are valid.\n";
        p1.displayPayment();
    }
    else
    {
        cout << "\nInvalid payment details!\n";
    }

    return 0;
}
