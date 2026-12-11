#include <iostream>
#include <limits>
#include "../Student/StudentManager.h"
#include "../FileHandling/FileManager.h"
using namespace HostelSystem;

static int read_int(const std::string& p) {
    int v; while (true) { std::cout << p; if (std::cin >> v) { std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return v; }
    std::cout << "Invalid number.\n"; std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); }
}
static std::string read_line(const std::string& p) { std::string s; std::cout << p; std::getline(std::cin, s); return trim_text(s); }

int main() {
    StudentManager mgr; FileManager files;
    const std::string txt = "students.txt", bin = "students.dat";
    mgr.set_list(files.load_text(txt));
    for (int ch = -1; ch != 0; ) {
        std::cout << "\n=== STUDENT & FILE SYSTEM ===\n1.Register 2.SearchID 3.Update 4.List 5.SortID 6.Save 7.Load 0.Exit\n";
        ch = read_int("Choice: ");
        try {
            if (ch == 1) {
                std::string id = read_line("ID: "), n = read_line("Name: "), p = read_line("Phone: ");
                int a = read_int("Age: "); std::string d = read_line("Dept: "), pr = read_line("Pref: ");
                mgr.add_student(Student(id, n, p, a, d, pr)); std::cout << "Registered.\n";
            } else if (ch == 2) {
                if (const Student* s = mgr.find_by_id(read_line("ID: "))) s->show_details(); else std::cout << "Not found.\n";
            } else if (ch == 3) {
                std::string id = read_line("ID: "), n = read_line("Name: "), p = read_line("Phone: ");
                int a = read_int("Age: "); std::string d = read_line("Dept: "), pr = read_line("Pref: ");
                std::cout << (mgr.update_student(id, n, p, a, d, pr) ? "Updated.\n" : "Not found.\n");
            } else if (ch == 4) mgr.show_all();
            else if (ch == 5) { mgr.sort_students([](const Student& a, const Student& b) { return a.get_id() < b.get_id(); }); mgr.show_all(); }
            else if (ch == 6) { files.save_text(mgr.get_list(), txt); files.save_binary(mgr.get_list(), bin); std::cout << "Saved.\n"; }
            else if (ch == 7) { mgr.set_list(read_int("1=Text 2=Bin: ") == 1 ? files.load_text(txt) : files.load_binary(bin)); std::cout << "Loaded " << mgr.get_count() << "\n"; }
            else if (ch != 0) std::cout << "Invalid option.\n";
        } catch (const std::exception& ex) { std::cout << "[Error] " << ex.what() << "\n"; }
    }
    return 0;
}
