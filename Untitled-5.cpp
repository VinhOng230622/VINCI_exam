#include <iostream>
#include <vector>
#include <fstream>
#include "Student.h"
using namespace std;

int main() {
    vector<Student> students;

    students.push_back(Student(101, "Nam", 3.8));
    students.push_back(Student(102, "Hoa", 2.9));
    students.push_back(Student(103, "Long", 3.2));

    cout << "Danh sach sinh vien:\n";
    for (const auto& sv : students) {
        sv.display();
    }

    // Ghi ra file CSV
    ofstream fout("students.csv");
    if (fout.is_open()) {
        fout << "IDNameGPA\n"; // dòng tiêu đề
        for (const auto& sv : students) {
            sv.writeToCSV(fout);
        }
        fout.close();
        cout << "Đã ghi danh sách vào file students.csv\n";
    } else {

        cout << "Không mở được file để ghi!\n";
    }

    return 0;
}
