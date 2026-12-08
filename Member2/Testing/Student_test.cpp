
#include "../DataDesign/Student.h"

int main()
{
    Student s1(
        "S101",
        "Arun",
        "CSE",
        "9876543210",
        "Chennai",
        1,
        "Ramesh",
        "9876501234"
    );

    if (s1.isValid())
    {
        cout << "\nStudent details are valid.\n";
        s1.displayStudent();
    }
    else
    {
        cout << "\nInvalid student details!\n";
    }

    return 0;
}