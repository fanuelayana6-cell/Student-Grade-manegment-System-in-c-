#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct Student {
    int id;
    char fullName[50];
    float marks;
};

string getGrade(float marks) {
    if (marks >= 90) return "A+";
    if (marks >= 85) return "A";
    if (marks >= 80) return "A-";
    if (marks >= 75) return "B+";
    if (marks >= 70) return "B";
    if (marks >= 65) return "B-";
    if (marks >= 60) return "C+";
    if (marks >= 55) return "C-";
    if (marks >= 50) return "C";
    if (marks >= 40) return "D";

    return "F";
}

void addStudent() {
    ofstream file("students.txt", ios::app);
    Student s;
    cout << "Enter Student ID: ";
    cin >> s.id;
    cin.ignore();
    cout << "Enter Full Name: ";
     cin.getline(s.fullName, 50);
    cout << "Enter Marks: ";
     cin >> s.marks;
    file << s.id << ", " << s.fullName << ", " << s.marks << ", " << getGrade(s.marks) << "\n";
    file.close();
    cout << "Student added successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    string line;
    cout<<"\nAll students:\n";
    cout<<"ID\tFull Name\tGrade\n";
    cout<<"==========================================\n";
    while (getline(file, line)) {
        cout << line << "\n";
    }
    file.close();
}

void searchStudent(int id) {
    ifstream file("students.txt");
    string line;
    while (getline(file, line)) {
        if (line.find(to_string(id) + ",") == 0) {
            cout << line << "\n";
            file.close();
            return;
        }
    }
    cout << "Student not found!\n";
    file.close();
}

void updateStudent(int id) {
    ifstream file("students.txt");
    ofstream tempFile("temp.txt");
    string line;
    bool found = false;
    while (getline(file, line)) {
        if (line.find(to_string(id) + ",") == 0) {
            Student s;
            cout << "Enter New Full Name: ";
            cin.ignore();
             cin.getline(s.fullName, 50);
            cout << "Enter New Marks: ";
            cin >> s.marks;
            tempFile << id << ", " << s.fullName << ", " << s.marks << ", " << getGrade(s.marks) << "\n";
            found = true;
        } else {
            tempFile << line << "\n";
        }
    }
    file.close();
     tempFile.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");
    if (found)
    cout << "Student updated successfully!\n";
    else cout << "Student not found!\n";
}

void deleteStudent(int id) {
    ifstream file("students.txt");
    ofstream tempFile("temp.txt");
    string line;
    bool found = false;
    while (getline(file, line)) {
        if (line.find(to_string(id) + ",") == 0) {
            found = true;
            continue;
        }
        tempFile << line << "\n";
    }
    file.close();
    tempFile.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");
    if (found)
    cout << "Student deleted successfully!\n";
    else cout << "Student not found!\n";
}

int main() {
    int choice, id;
    do {
        cout<<"STUDENT GRADE MANAGMENT SYSTEM\n";
        cout<<"=============================\n";
        cout << "   1. Add Student\n";
        cout <<"   2. Display Students\n";
        cout <<"   3. Search Student\n";
        cout <<"   4. Update Student\n";
        cout <<"   5. Delete Student\n";
        cout <<"   6. Exit\n";
        cout<<"    Choose an option: ";
        cin >> choice;
        switch (choice) {
            case 1: addStudent();
            break;
            case 2: displayStudents();
            break;
            case 3: cout << "Enter Student ID to Search: ";
            cin >> id;
            searchStudent(id);
            break;
            case 4: cout << "Enter Student ID to Update: ";
             cin >> id;
             updateStudent(id);
             break;
            case 5: cout << "Enter Student ID to Delete: ";
            cin >> id; deleteStudent(id);
            break;
            case 6: cout << "Exiting program.\n";
             break;
            default: cout << "Invalid option!\n";
        }
    } while (choice != 6);
    return 0;
}
