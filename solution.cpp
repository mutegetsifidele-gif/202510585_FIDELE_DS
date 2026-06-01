#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

struct Student {
    string rollNumber;
    string name;
    int age;
};

Student students[100];
int countStudents = 0;
void loadStudents() {
    countStudents = 0;

    ifstream file("student.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string roll, name, ageStr;

        getline(ss, roll, ',');
        getline(ss, name, ',');
        getline(ss, ageStr, ',');

        students[countStudents].rollNumber = roll;
        students[countStudents].name = name;

        countStudents++;
    }

    file.close();
}
void saveStudents() {
    ofstream file("student.txt");

    for (int i = 0; i < countStudents; i++) {
        file << students[i].rollNumber << ","
             << students[i].name << ","
             << students[i].age << endl;
    }

    file.close();
}
void displayStudents() {
    loadStudents();

    cout << "\n===== ALL STUDENTS =====\n";

    if (countStudents == 0) {
        cout << "No records found.\n";
        return;
    }

    cout << "Roll Number\tName\t\tAge\n";
    cout << "-----------------------------------\n";

    for (int i = 0; i < countStudents; i++) {
        cout << students[i].rollNumber << "\t"
             << students[i].name << "\t\t"
             << students[i].age << endl;
    }
}
void searchStudent() {
    loadStudents();

    string roll;
    cout << "\nEnter Roll Number: ";
    cin >> roll;

    bool found = false;

    for (int i = 0; i < countStudents; i++) {
        if (students[i].rollNumber == roll) {
            cout << "\nStudent Found\n";
            cout << "Roll Number: " << students[i].rollNumber << endl;
            cout << "Name: " << students[i].name << endl;
            cout << "Age: " << students[i].age << endl;

            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student not found.\n";
}
void updateStudent() {
    loadStudents();

    string roll;
    cout << "\nEnter Roll Number to update: ";
    cin >> roll;

    bool found = false;

    for (int i = 0; i < countStudents; i++) {
        if (students[i].rollNumber == roll) {

            cout << "Current Name: " << students[i].name << endl;
            cout << "Current Age: " << students[i].age << endl;

            cout << "Enter New Name: ";
            cin >> students[i].name;

            cout << "Enter New Age: ";
            cin >> students[i].age;

            found = true;
            break;
        }
    }

    if (found) {
        saveStudents();
        cout << "Student updated successfully.\n";
    } else {
        cout << "Student not found.\n";
    }
}
void deleteStudent() {
    loadStudents();

    string roll;
    cout << "\nEnter Roll Number to delete: ";
    cin >> roll;

    bool found = false;

    for (int i = 0; i < countStudents; i++) {
        if (students[i].rollNumber == roll) {

            for (int j = i; j < countStudents - 1; j++) {
                students[j] = students[j + 1];
            }

            countStudents--;
            found = true;
            break;
        }
    }

    if (found) {
        saveStudents();
        cout << "Student deleted successfully.\n";
    } else {
        cout << "Student not found.\n";
    }
}

int main() {
    ifstream check("student.txt");

    if (!check) {
        ofstream file("student.txt");

        file << "202312051,lithacynthia,18" << endl;
        file << "202312052,dessama,18" << endl;
        file << "202312053,david,20" << endl;

        file.close();
    }

    check.close();

    int choice;

    do {
        cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Display All Students\n";
        cout << "2. Search Student\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                displayStudents();
                break;

            case 2:
                searchStudent();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "Thank you.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}