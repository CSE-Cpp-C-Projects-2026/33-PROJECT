// HostelManagementSystem.cpp : Member 1 Student & File Handling Application
#include <iostream>
#include <limits>
#include <string>
#include "../Utilities/Validation.h"
#include "../Student/StudentManager.h"
#include "../FileHandling/FileManager.h"
using namespace HostelSystem;

static int readInt(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) { std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return val; }
        std::cout << "Invalid number. Try again.\n";
        std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
static std::string readLine(const std::string& prompt) { std::string s; std::cout << prompt; std::getline(std::cin, s); return Validation::trim(s); }

int main() {
    StudentManager manager; FileManager files("students.txt");
    const std::string textPath = "students.txt", binPath = "students.dat";
    manager.setStudents(files.loadTextFile(textPath));
    for (int choice = -1; choice != 0; ) {
        std::cout << "\n=== HOSTEL STUDENT & FILE SYSTEM ===\n1. Register  2. Search ID  3. Search Name  4. Update\n5. List All  6. Sort       7. Save Files   8. Load Files  0. Exit\n";
        choice = readInt("Enter choice: ");
        try {
            if (choice == 1) {
                std::string id = readLine("ID: "), name = readLine("Name: "), phone = readLine("Phone: ");
                int age = readInt("Age: ");
                std::string dept = readLine("Department: "), pref = readLine("Hostel Preference: ");
                Student s(id, name, phone, age, dept, pref);
                manager.addStudent(s); files.appendTextFile(s, textPath);
                std::cout << "Registered and appended.\n";
            } else if (choice == 2) {
                const Student* s = manager.findById(readLine("Enter ID: "));
                if (s) s->displayDetails(); else std::cout << "Student not found.\n";
            } else if (choice == 3) {
                auto list = manager.findByName(readLine("Enter Name query: "));
                if (list.empty()) std::cout << "No matching students.\n";
                for (const auto& s : list) std::cout << s << "\n";
            } else if (choice == 4) {
                std::string id = readLine("ID to update: "), name = readLine("New Name: "), phone = readLine("New Phone: ");
                int age = readInt("New Age: ");
                std::string dept = readLine("New Dept: "), pref = readLine("New Pref: ");
                if (manager.updateStudent(id, name, phone, age, dept, pref)) std::cout << "Updated.\n";
                else std::cout << "Student not found.\n";
            } else if (choice == 5) manager.displayAllStudents();
            else if (choice == 6) {
                int m = readInt("1=By ID, 2=By Name: ");
                if (m == 1) manager.sortById(); else if (m == 2) manager.sortByName(); else std::cout << "Invalid option.\n";
                manager.displayAllStudents();
            } else if (choice == 7) {
                files.saveTextFile(manager.getStudents(), textPath); files.saveBinaryFile(manager.getStudents(), binPath);
                std::cout << "Saved to text and binary files.\n";
            } else if (choice == 8) {
                int m = readInt("1=Load Text, 2=Load Binary: ");
                if (m == 1) manager.setStudents(files.loadTextFile(textPath));
                else if (m == 2) manager.setStudents(files.loadBinaryFile(binPath));
                else std::cout << "Invalid option.\n";
                std::cout << "Loaded " << manager.getCount() << " record(s).\n";
            } else if (choice != 0) std::cout << "Invalid menu option. Choose 0-8.\n";
        } catch (const std::exception& ex) { std::cout << "[Error] " << ex.what() << "\n"; }
    }
    return 0;
}
