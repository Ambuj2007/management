
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdio>
using namespace std;

struct Student {
    int roll;
    char name[50];
    char branch[30];
    float marks;
};

// Add a new student
void addStudent() {
    Student s;

    ofstream file("students.dat", ios::binary | ios::app);

    cout << "\nEnter Roll Number: ";
    cin >> s.roll;

    cout << "Enter Name: ";
    cin.ignore();
    cin.getline(s.name, 50);

    cout << "Enter Branch: ";
    cin.getline(s.branch, 30);

    cout << "Enter Marks: ";
    cin >> s.marks;

    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "\nStudent record added successfully!\n";
}

// Display all students
void displayStudents() {
    Student s;

    ifstream file("students.dat", ios::binary);

    if (!file) {
        cout << "\nNo records found!\n";
        return;
    }

    cout << "\n";
    cout << left << setw(10) << "Roll"
         << setw(25) << "Name"
         << setw(15) << "Branch"
         << setw(10) << "Marks" << endl;

    cout << "------------------------------------------------------------\n";

    while (file.read((char*)&s, sizeof(s))) {
        cout << left << setw(10) << s.roll
             << setw(25) << s.name
             << setw(15) << s.branch
             << setw(10) << s.marks << endl;
    }

    file.close();
}

// Search student by roll number
void searchStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            cout << "\nStudent Found!\n";
            cout << "Roll Number: " << s.roll << endl;
            cout << "Name: " << s.name << endl;
            cout << "Branch: " << s.branch << endl;
            cout << "Marks: " << s.marks << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nStudent record not found!\n";
    }
}

// Update student record
void updateStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    fstream file("students.dat",
                 ios::binary | ios::in | ios::out);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            cout << "Enter New Name: ";
            cin.ignore();
            cin.getline(s.name, 50);

            cout << "Enter New Branch: ";
            cin.getline(s.branch, 30);

            cout << "Enter New Marks: ";
            cin >> s.marks;

            file.seekp(-static_cast<streamoff>(sizeof(s)),
                       ios::cur);

            file.write((char*)&s, sizeof(s));

            found = true;
            cout << "\nRecord updated successfully!\n";
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nStudent record not found!\n";
    }
}

// Delete student record
void deleteStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            found = true;
        } else {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    if (found) {
        remove("students.dat");
        rename("temp.dat", "students.dat");

        cout << "\nRecord deleted successfully!\n";
    } else {
        remove("temp.dat");
        cout << "\nStudent record not found!\n";
    }
}

// Main menu
int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nExiting program...\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
