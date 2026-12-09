#include <iostream>
#include <limits>
#include "../Student/StudentManager.h"
#include "../FileHandling/FileManager.h"
using namespace HostelSystem;

static int readInt(const std::string& p) {
    int v; while (true) { std::cout << p; if (std::cin >> v) { std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return v; }
    std::cout << "Invalid number.\n"; std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
}
static std::string readLine(const std::string& p) { std::string s; std::cout << p; std::getline(std::cin, s); return Validation::trim(s); }

int main() {
    StudentManager mgr; FileManager files("students.txt");
    const std::string txt = "students.txt", bin = "students.dat";
    mgr.setStudents(files.loadTextFile(txt));
    for (int ch = -1; ch != 0; ) {
        std::cout << "\n=== STUDENT & FILE SYSTEM ===\n1.Register 2.SearchID 3.SearchName 4.Update 5.List 6.Sort 7.Save 8.Load 0.Exit\n";
        ch = readInt("Choice: ");
        try {
            if (ch == 1) {
                std::string id = readLine("ID: "), n = readLine("Name: "), p = readLine("Phone: ");
                int a = readInt("Age: "); std::string d = readLine("Dept: "), pr = readLine("Pref: ");
                Student s(id, n, p, a, d, pr); mgr.addStudent(s); files.appendTextFile(s, txt); std::cout << "Registered.\n";
            } else if (ch == 2) {
                if (const Student* s = mgr.findById(readLine("ID: "))) s->displayDetails(); else std::cout << "Not found.\n";
            } else if (ch == 3) {
                auto list = mgr.findByName(readLine("Name: "));
                if (list.empty()) std::cout << "No matches.\n"; else for (const auto& s : list) std::cout << s << "\n";
            } else if (ch == 4) {
                std::string id = readLine("ID: "), n = readLine("Name: "), p = readLine("Phone: ");
                int a = readInt("Age: "); std::string d = readLine("Dept: "), pr = readLine("Pref: ");
                std::cout << (mgr.updateStudent(id, n, p, a, d, pr) ? "Updated.\n" : "Not found.\n");
            } else if (ch == 5) mgr.displayAll();
            else if (ch == 6) { int m = readInt("1=ID 2=Name: "); if (m == 1) mgr.sortById(); else mgr.sortByName(); mgr.displayAll(); }
            else if (ch == 7) { files.saveTextFile(mgr.getStudents(), txt); files.saveBinaryFile(mgr.getStudents(), bin); std::cout << "Saved.\n"; }
            else if (ch == 8) { mgr.setStudents(readInt("1=Text 2=Bin: ") == 1 ? files.loadTextFile(txt) : files.loadBinaryFile(bin)); std::cout << "Loaded " << mgr.getCount() << "\n"; }
            else if (ch != 0) std::cout << "Invalid option.\n";
        } catch (const std::exception& ex) { std::cout << "[Error] " << ex.what() << "\n"; }
    }
    return 0;
}
