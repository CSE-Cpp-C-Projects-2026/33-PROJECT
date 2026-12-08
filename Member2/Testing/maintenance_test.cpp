
#include "../DataDesign/Maintenance.h"

int main()
{
    Maintenance m1(
        "M101",
        "R101",
        "S101",
        "Electrical",
        "Fan is not working",
        "2026-12-01",
        "High",
        "Pending"
    );

    try
    {
        m1.validate();

        cout << "\nMaintenance complaint is valid.\n";
        m1.displayMaintenance();
    }
    catch (const invalid_argument& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}
