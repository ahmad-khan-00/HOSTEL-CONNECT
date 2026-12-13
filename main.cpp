#include "config.h"
#include "auth.h"
#include "storage.h"
#include "student.h"

// Temporary placeholder portal loops (will be replaced by warden.h, student.h, maintenance.h in Step 4)
void runTempWardenPortal(int roomGrid[][ROOMS_PER_FLOOR]) {
    int choice = -1;
    do {
        printBanner("WARDEN PORTAL (PREVIEW)");
        cout << "Vacant Rooms (Recursive Check): "
             << countEmptyRoomsRecursive(roomGrid, 0, 0) << " / "
             << (FLOORS * ROOMS_PER_FLOOR) << "\n";
        cout << "0. Logout to Main Menu\n";
        cout << "Select option: ";

        if (!(cin >> choice)) {
            clearBadInput();
            continue;
        }
        if (choice != 0) {
            cout << "Warden features coming in Step 4.\n";
        }
    } while (choice != 0);
}

void runTempStudentPortal(Student* sPtr) {
    int choice = -1;
    do {
        printBanner("STUDENT PORTAL (PREVIEW)");
        cout << "Logged in as: " << sPtr->name << " (Reg #: " << sPtr->id << ")\n";
        cout << "0. Logout to Main Menu\n";
        cout << "Select option: ";

        if (!(cin >> choice)) {
            clearBadInput();
            continue;
        }
        if (choice != 0) {
            cout << "Student features coming in Step 4.\n";
        }
    } while (choice != 0);
}

void runTempMaintPortal() {
    int choice = -1;
    do {
        printBanner("MAINTENANCE PORTAL (PREVIEW)");
        cout << "0. Logout to Main Menu\n";
        cout << "Select option: ";

        if (!(cin >> choice)) {
            clearBadInput();
            continue;
        }
        if (choice != 0) {
            cout << "Maintenance features coming in Step 4.\n";
        }
    } while (choice != 0);
}

int main() {
    // Core System Arrays
    int roomGrid[FLOORS][ROOMS_PER_FLOOR] = {0};
    Student students[MAX_STUDENTS];
    int studentCount = 0;

    Ticket tickets[MAX_TICKETS];
    int ticketCount = 0;

    LeaveRequest leaves[MAX_LEAVES];
    int leaveCount = 0;

    // Temporary sample student so you can test Student Login before Step 3 (storage.cpp) is added
    students[0] = {2026076, "Ahmad Mustafa Khan", "pass123", 0, 0, 0.0, ""};
    roomGrid[0][0] = 2026076;
    studentCount = 1;

    int roleChoice = -1;
    do {
        printBanner("HOSTEL-CONNECT | GIKI CS-101");
        cout << "1. Warden Portal\n";
        cout << "2. Student Portal\n";
        cout << "3. Maintenance Staff Portal\n";
        cout << "0. Exit System\n";
        cout << "Select your role: ";

        if (!(cin >> roleChoice)) {
            clearBadInput();
            cout << "Invalid input. Please enter a number (0-3).\n";
            continue;
        }

        switch (roleChoice) {
            case 1:
                if (loginWarden()) {
                    runTempWardenPortal(roomGrid);
                }
                break;
            case 2: {
                Student* activeStudent = loginStudent(students, studentCount);
                if (activeStudent != nullptr) {
                    runTempStudentPortal(activeStudent);
                }
                break;
            }
            case 3:
                if (loginMaintenance()) {
                    runTempMaintPortal();
                }
                break;
            case 0:
                cout << "Exiting HOSTEL-CONNECT. Goodbye!\n";
                break;
            default:
                cout << "Invalid selection. Please choose 0-3.\n";
        }
    } while (roleChoice != 0);

    return 0;
}