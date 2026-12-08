
#include "../DataDesign/Allocation.h"

int main()
{
    Allocation a1(
        "A101",
        "S101",
        "R101",
        "2026-12-01",
        "2026-12-02",
        "",
        "Active"
    );

    if (a1.isValid())
    {
        cout << "\nAllocation details are valid.\n";
        a1.displayAllocation();
    }
    else
    {
        cout << "\nInvalid allocation details!\n";
    }

    return 0;
}
