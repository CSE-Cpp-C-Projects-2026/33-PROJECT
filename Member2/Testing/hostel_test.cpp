
#include "../DataDesign/Hostel.h"

int main()
{
    Hostel h1(
        "H101",
        "Boys Hostel",
        "Block A",
        "College Campus",
        4
    );

    if (h1.isValid())
    {
        cout << "\nHostel details are valid.\n";
        h1.displayHostel();
    }
    else
    {
        cout << "\nInvalid hostel details!\n";
    }

    return 0;
}
