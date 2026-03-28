#pragma once
#include <iostream>
#include <fstream>
using namespace std;

class Student {
private:
    int id;
    string name;
    float gpa;

public:
    Student() {
        id = 0;
        name = "";
        gpa = 0.0;
    }

    Student(int id, string name, float gpa) {
        this->id = id;
        this->name = name;
        setGPA(gpa);
    }

    ~Student() {
        // Có thể log hoặc cleanup gì đó ở đây nếu cần
    }

    void setID(int id) {
        this->id = id;
    }

    void setName(string name) {
        this->name = name;
    }

    void setGPA(float gpa) {
        if (gpa >= 0 && gpa <= 4.0)
            this->gpa = gpa;
        else
            this->gpa = 0.0;
    }

    int getID() const { return id; }
    string getName() const { return name; }
    float getGPA() const { return gpa; }

    void display() const {
        cout << "ID: " << id << " || Name: " << name << " || GPA: " << gpa << endl;
    }

    void writeToCSV(ofstream& fout) const {
        fout << id << "," << name << "," << gpa << endl;
    }
};
