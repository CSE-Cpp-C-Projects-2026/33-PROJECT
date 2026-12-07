// HostelManagementSystem.cpp : Main entry point for Member 1 foundation and integration.

#include <iostream>
#include "../Utilities/Date.h"
#include "../Utilities/Validation.h"
#include "../Student/Person.h"
#include "../Student/Student.h"
#include "../Student/StudentManager.h"
#include "../FileHandling/FileManager.h"

using namespace HostelSystem;

int main() {
    std::cout << "==============================================\n";
    std::cout << " HOSTEL ROOM ALLOCATION & MAINTENANCE SYSTEM\n";
    std::cout << " Member 1 Foundation (Block 1 Verification)\n";
    std::cout << "==============================================\n\n";

    try {
        StudentManager manager;
        FileManager fileManager("students.txt");

        Student sample("STU101", "Aarav Sharma", "9876543210", 19, "CSE", "Block-A");
        manager.addStudent(sample);

        // Polymorphic base-class pointer check
        const Person* personPtr = manager.findById("STU101");
        if (personPtr != nullptr) {
            std::cout << "Registered Sample Student:\n";
            personPtr->displayDetails();
        }

        Date today(8, 12, 2026);
        std::cout << "\nDate Check (" << today.toString() << "): "
                  << (Validation::isValidDate(today) ? "Valid" : "Invalid") << "\n";
        std::cout << "Total Students in Manager: " << manager.getCount() << "\n";
        std::cout << "Default File Configured  : " << fileManager.getFileName() << "\n";
    } catch (const HostelException& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
