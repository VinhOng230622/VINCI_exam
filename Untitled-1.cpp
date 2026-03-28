
#include <iostream>
#include <string>
using namespace std;

// Lớp Student
class Student {
public:
    int id;
    string name;
    float gpa;

    Student(int id, string name, float gpa) {
        this->id = id;
        this->name = name;
        this->gpa = gpa;
    }

    void display() {
        cout << "ID: " << id << " || Name: " << name << " || GPA: " << gpa << endl;
    }
};

// Lớp StudentList
class StudentList {
private:
    Student** students;
    int size;
    int capacity;

public:
    StudentList(int capacity) {
        this->capacity = capacity;
        this->size = 0;
        students = new Student*[capacity];
    }

    ~StudentList() {
        for (int i = 0; i < size; i++) {
            delete students[i];
        }
        delete[] students;
    }

    void addStudent(int id, string name, float gpa) {
        if (size < capacity) {
            students[size++] = new Student(id, name, gpa);
        } else {
            cout << "Danh sách đã đầy, không thể thêm sinh viên mới!" << endl;
        }
    }

    void displayStudents() {
        cout << "Danh sách sinh viên:\n";
        for (int i = 0; i < size; i++) {
            students[i]->display();
        }
    }
};

// Hàm main
int main() {
    StudentList studentList(5); // Cho phép tối đa 5 sinh viên

    // Thêm sinh viên
    studentList.addStudent(1, "Nguyen Van A", 3.5);
    studentList.addStudent(2, "Tran Thi B", 3.8);
    studentList.addStudent(3, "Le Van C", 3.2);
    studentList.addStudent(4, "Pham Van D", 3.9);
    studentList.addStudent(5, "Hoang Thi E", 3.6);

    // Hiển thị danh sách sinh viên
    studentList.displayStudents();

    return 0;
}