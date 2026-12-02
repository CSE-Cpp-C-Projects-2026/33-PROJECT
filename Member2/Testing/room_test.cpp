
#include "../DataDesign/Room.h"

int main()
{
    Room r1(
        "R101",
        "H101",
        1,
        101,
        "Double Sharing",
        2,
        "Fan, Light, Attached Bathroom",
        "Available"
    );

    if (r1.isValid())
    {
        cout << "\nRoom details are valid.\n";
        r1.displayRoom();
    }
    else
    {
        cout << "\nInvalid room details!\n";
    }

    return 0;
}
