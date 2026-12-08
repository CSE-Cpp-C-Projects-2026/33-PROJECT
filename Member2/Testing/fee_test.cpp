
#include "../DataDesign/Fee.h"

int main()
{
    Fee f1(
        "F101",
        "S101",
        "December 2026",
        "2026-12-10",
        10000,
        1000
    );

    if (f1.isValid())
    {
        cout << "\nFee details are valid.\n";
        f1.displayFee();
    }
    else
    {
        cout << "\nInvalid fee details!\n";
    }

    return 0;
}
