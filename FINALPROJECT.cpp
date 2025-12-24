#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

// Base User Class
class User {
public:
    string userID, username, password, role;
    User(string userID, string username, string password, string role)
        : userID(userID), username(username), password(password), role(role) {}

    void displayDetails() {
        cout << "User ID: " << userID << endl;
        cout << "Username: " << username << endl;
        cout << "Role: " << role << endl;
    }
};

// Room Management
class Room {
public:
    static void viewAssignedRoom(const string& studentID) {
        ifstream file("rooms.txt");
        if (!file) {
            cout << "Room file not found!\n";
            return;
        }

        string line;
        cout << "\n=== Assigned Room Details ===\n";
        bool found = false;
        while (getline(file, line)) {
            if (line.find(studentID) != string::npos) {
                cout << line << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "No room assigned for student ID: " << studentID << endl;
        }
        file.close();
    }

    static void manageRooms() {
        int choice;
        cout << "\n=== Room Management ===\n";
        cout << "1. Assign Room\n";
        cout << "2. View All Rooms\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: assignRoom(); break;
            case 2: viewRooms(); break;
            default: cout << "Invalid choice!" << endl; break;
        }
    }

    static void assignRoom() {
        string studentID, roomID, roomType, roomStatus;
        int capacity;

        cout << "Enter Student ID: "; cin >> studentID;
        cout << "Enter Room ID: "; cin >> roomID;
        cout << "Enter Room Type (Single/Double/AC/Non-AC): "; cin >> roomType;
        cout << "Enter Room Status (Available/Occupied): "; cin >> roomStatus;
        cout << "Enter Capacity: "; cin >> capacity;

        ofstream file("rooms.txt", ios::app);
        file << studentID << "|" << roomID << "|" << roomType << "|" << roomStatus << "|" << capacity << endl;
        file.close();

        cout << "Room assigned successfully.\n";
    }

    static void viewRooms() {
        ifstream file("rooms.txt");
        if (!file) {
            cout << "Room file not found!\n";
            return;
        }

        string line;
        cout << "\n=== Room List ===\n";
        bool empty = true;
        while (getline(file, line)) {
            cout << line << endl;
            empty = false;
        }
        if (empty) {
            cout << "No rooms have been added yet.\n";
        }
        file.close();
    }
};

// Fee Management
class Fee {
public:
    static void viewFeeDetails(const string& studentID) {
        ifstream file("fees.txt");
        if (!file) {
            cout << "Fee file not found!\n";
            return;
        }

        string line;
        bool found = false;

        cout << "\n=== Fee Details ===\n";
        while (getline(file, line)) {
            if (line.find(studentID) != string::npos) {
                cout << line << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "No fee record found for Student ID: " << studentID << endl;
        }

        file.close();
    }

    static void addFeeDetails(const string& studentID, const string& amount, const string& status) {
        ofstream file("fees.txt", ios::app);
        if (!file) {
            cout << "Unable to open fees.txt!\n";
            return;
        }
        file << studentID << " | Amount: " << amount << " | Status: " << status << endl;
        file.close();
        cout << "Fee details added successfully!\n";
    }
};

// Complaint Handling
class Complaint {
public:
    static void lodgeComplaint(const string& studentID) {
        string complaint;
        cin.ignore();
        cout << "Enter your complaint: ";
        getline(cin, complaint);

        ofstream file("complaints.txt", ios::app);
        file << studentID << ": " << complaint << endl;
        file.close();

        cout << "Complaint lodged successfully!\n";
    }

    static void viewComplaints() {
        ifstream file("complaints.txt");
        if (!file) {
            cout << "Complaints file not found!\n";
            return;
        }

        string line;
        cout << "\n=== Complaints List ===\n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }
};

// Visitor Log
class Visitor {
public:
    static void logVisitor() {
        string name, purpose;
        cin.ignore();
        cout << "Enter Visitor Name: ";
        getline(cin, name);
        cout << "Enter Purpose of Visit: ";
        getline(cin, purpose);

        ofstream file("visitors.txt", ios::app);
        file << name << " | Purpose: " << purpose << endl;
        file.close();

        cout << "Visitor logged successfully!\n";
    }
};

// Staff Attendance
class StaffAttendance {
public:
    static void recordAttendance() {
        string staffName, status;
        cin.ignore();
        cout << "Enter Staff Name: "; getline(cin, staffName);
        cout << "Enter Attendance Status (Present/Absent): "; getline(cin, status);

        ofstream file("staff_attendance.txt", ios::app);
        file << staffName << " | Status: " << status << endl;
        file.close();

        cout << "Attendance recorded successfully!\n";
    }

    static void viewAttendance() {
        ifstream file("staff_attendance.txt");
        if (!file) {
            cout << "Attendance file not found!\n";
            return;
        }

        string line;
        cout << "\n=== Staff Attendance Records ===\n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }
};

// Mess Management
class MessManagement {
public:
    static void viewMessDetails() {
        ifstream file("mess.txt");
        if (!file) {
            cout << "Mess file not found!\n";
            return;
        }

        string line;
        cout << "\n=== Today's Mess Menu ===\n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }

    static void addMessMeal() {
        string meal;
        cin.ignore();
        cout << "Enter today's mess menu: ";
        getline(cin, meal);

        ofstream file("mess.txt", ios::app);
        file << meal << endl;
        file.close();

        cout << "Mess meal added successfully!\n";
    }
};

// Student Class
class Student : public User {
public:
    string studentName, studentid, hostelno, guardianName, guardianContact;

    Student(string userID, string studentName, string hostelID, string guardianName, string guardianContact)
        : User(userID, "", "", "Student"), studentName(studentName), studentid(userID), hostelno(hostelID), guardianName(guardianName), guardianContact(guardianContact) {}

    void addDetails() {
        ofstream file("students.txt", ios::app);
        file  << studentName << "|" << studentid << "|" << hostelno << "|" << guardianName << "|" << guardianContact << "|" << endl;
        file.close();

        cout << "Student details added successfully!\n";
    }

    static void viewStudentDetails() {
        ifstream file("students.txt");
        if (!file) {
            cout << "Students file not found!\n";
            return;
        }

        string line;
        cout << "\n=== Student Details ===\n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }
};

// Admin Class
class Admin : public User {
public:
    Admin(string userID, string username, string password)
        : User(userID, username, password, "Admin") {}

    static void addStudentDetails() {
        string userID, name, hostel, guardian, contact;
        cout << "Enter Student ID: "; cin >> userID;
        cin.ignore();
        cout << "Enter Student Name: "; getline(cin, name);
        cout << "Enter Hostel ID: "; getline(cin, hostel);
        cout << "Enter Guardian Name: "; getline(cin, guardian);
        cout << "Enter Guardian Contact: "; getline(cin, contact);

        ofstream file("students.txt", ios::app);
        file << userID << "|" << name << "|" << hostel << "|" << guardian << "|" << contact << "|" << endl;
        file.close();

        cout << "Student details added successfully!\n";
    }

    static void displayMenu() {
        int choice;
        do {
            cout << "\n=== Admin Menu ===\n";
            cout << "1. Manage Rooms\n";
            cout << "2. View All Rooms\n";
            cout << "3. Record Staff Attendance\n";
            cout << "4. View Staff Attendance\n";
            cout << "5. View Complaints\n";
            cout << "6. Log Visitor\n";
            cout << "7. View Mess Details\n";
            cout << "8. Add Fee Details\n";
            cout << "9. Add Mess Meal\n";
            cout << "10. Add Student Detail\n";
            cout << "11. View Student Details\n";
            cout << "12. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: Room::manageRooms(); break;
                case 2: Room::viewRooms(); break;
                case 3: StaffAttendance::recordAttendance(); break;
                case 4: StaffAttendance::viewAttendance(); break;
                case 5: Complaint::viewComplaints(); break;
                case 6: Visitor::logVisitor(); break;
                case 7: MessManagement::viewMessDetails(); break;
                case 8: {
                    string id, amount, status;
                    cout << "Enter Student ID: "; cin >> id;
                    cout << "Enter Amount: "; cin >> amount;
                    cout << "Enter Payment Status (Paid/Unpaid): "; cin >> status;
                    Fee::addFeeDetails(id, amount, status);
                    break;
                }
                case 9: MessManagement::addMessMeal(); break;
                case 10: addStudentDetails(); break;
                case 11: Student::viewStudentDetails(); break;
                case 12: cout << "Logging out...\n"; break;
                default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 12);
    }
};

int main() {
    int choice;
    cout << "=== Hostel Management System Login ===\n";
    cout << "1. Admin Login\n";
    cout << "2. Student Login\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        string username, password;
        cout << "Enter Username: ";
        cin >> username;
        cout << "Enter Password: ";
        cin >> password;

        if (username == "anish" && password == "1234") {
            cout << "Login successful as Admin.\n";
            Admin admin("1", "anish", "1234");
            admin.displayMenu();
        } else {
            cout << "Invalid admin credentials.\n";
        }
    } else if (choice == 2) {
        string studentID;
        cout << "Enter your Student ID: ";
        cin >> studentID;
        int studentChoice;
        do {
            cout << "\n=== Student Menu ===\n";
            cout << "1. View Assigned Room\n";
            cout << "2. View Fee Details\n";
            cout << "3. View Mess Menu\n";
            cout << "4. Lodge Complaint\n";
            cout << "5. Add detail\n";
            cout << "6. Exit\n";
            cout << "Enter choice: ";
            cin >> studentChoice;

            switch (studentChoice) {
                case 1: Room::viewAssignedRoom(studentID); break;
                case 2: Fee::viewFeeDetails(studentID); break;
                case 3: MessManagement::viewMessDetails(); break;
                case 4: Complaint::lodgeComplaint(studentID); break;
                case 5: Admin::addStudentDetails(); break;
                case 6: cout << "Logging out...\n"; break;
                default: cout << "Invalid choice!\n"; break;
            }
        } while (studentChoice != 6);
    } else {
        cout << "Invalid choice! Exiting.\n";
    }

    return 0;
}
