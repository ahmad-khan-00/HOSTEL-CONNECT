#include "student.h"

// Feature 1: Uses a pointer (activeStudent) to show the student's room & fines
void viewStudentProfile(Student* activeStudent) {
    printBanner("MY PROFILE, ROOM & FINES");
    cout << "Name         : " << activeStudent->name << "\n";
    cout << "Reg #        : " << activeStudent->id << "\n";

    // Check if the Warden has assigned a room yet (-1 means not assigned)
    if (activeStudent->floor == -1 || activeStudent->room == -1) {
        cout << "Assigned Room: Not Assigned Yet\n";
    } else {
        // Add +1 because arrays start at 0, but floors/rooms start at 1
        cout << "Assigned Room: Floor " << (activeStudent->floor + 1)
             << ", Room " << (activeStudent->room + 1) << "\n";
    }

    cout << "Pending Dues : PKR " << activeStudent->dues << "\n";
    if (activeStudent->dues > 0) {
        cout << "Fine Reason  : " << activeStudent->fineReason << "\n";
    }
}

// Feature 2: Adds a new leave request (uses pass-by-reference int& leaveCount)
void applyForLeave(Student* activeStudent, LeaveRequest leaves[], int& leaveCount) {
    printBanner("APPLY FOR LEAVE");

    if (leaveCount >= MAX_LEAVES) {
        cout << "Cannot submit more leave requests (limit reached).\n";
        return;
    }

    string reason;
    int days;

    cin.ignore(); // Clear leftover Enter key from menu input
    cout << "Enter reason for leave: ";
    getline(cin, reason);

    cout << "Enter number of days: ";
    if (!(cin >> days) || days <= 0) {
        clearBadInput();
        cout << "Invalid number of days.\n";
        return;
    }

    // Store the new leave request in the next empty slot of leaves[]
    leaves[leaveCount].leaveId = 101 + leaveCount;
    leaves[leaveCount].studentId = activeStudent->id;
    leaves[leaveCount].reason = reason;
    leaves[leaveCount].days = days;
    leaves[leaveCount].status = "Pending";

    cout << "Leave submitted! Your Leave ID is #" << leaves[leaveCount].leaveId << "\n";
    leaveCount++; // Increase total leave count
}

// Feature 3: Logs a maintenance complaint (uses pass-by-reference int& ticketCount)
void submitComplaint(Student* activeStudent, Ticket tickets[], int& ticketCount) {
    printBanner("SUBMIT MAINTENANCE COMPLAINT");

    if (ticketCount >= MAX_TICKETS) {
        cout << "Ticket list is full.\n";
        return;
    }

    string issue;
    cin.ignore(); // Clear leftover Enter key from menu input
    cout << "Describe the problem (e.g., broken fan or light): ";
    getline(cin, issue);

    // Store the new ticket in the next empty slot of tickets[]
    tickets[ticketCount].ticketId = 501 + ticketCount;
    tickets[ticketCount].studentId = activeStudent->id;
    tickets[ticketCount].issue = issue;
    tickets[ticketCount].status = "Open";
    tickets[ticketCount].repairCost = 0.0;

    cout << "Complaint submitted! Your Ticket ID is #" << tickets[ticketCount].ticketId << "\n";
    ticketCount++; // Increase total ticket count
}

// Feature 4: Loops through arrays to show only this student's leaves & tickets
// (Uses pass-by-value for ticketCount & leaveCount since we only read them)
void trackMyRequests(Student* activeStudent,
                     Ticket tickets[], int ticketCount,
                     LeaveRequest leaves[], int leaveCount) {
    printBanner("MY LEAVES & REPAIR TICKETS");

    cout << "--- My Leave Applications ---\n";
    bool hasLeaves = false;
    for (int i = 0; i < leaveCount; i++) {
        if (leaves[i].studentId == activeStudent->id) {
            cout << "Leave #" << leaves[i].leaveId
                 << " | Days: " << leaves[i].days
                 << " | Reason: " << leaves[i].reason
                 << " | Status: " << leaves[i].status << "\n";
            hasLeaves = true;
        }
    }
    if (!hasLeaves) {
        cout << "No leave applications found.\n";
    }

    cout << "\n--- My Maintenance Complaints ---\n";
    bool hasTickets = false;
    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].studentId == activeStudent->id) {
            cout << "Ticket #" << tickets[i].ticketId
                 << " | Issue: " << tickets[i].issue
                 << " | Status: " << tickets[i].status << "\n";
            hasTickets = true;
        }
    }
    if (!hasTickets) {
        cout << "No maintenance complaints found.\n";
    }
}

// Student Portal menu loop
void runStudentPortal(Student* activeStudent,
                      Ticket tickets[], int& ticketCount,
                      LeaveRequest leaves[], int& leaveCount) {
    int choice = -1;
    do {
        printBanner("STUDENT PORTAL");
        cout << "Welcome, " << activeStudent->name
             << " (Reg #: " << activeStudent->id << ")\n\n";
        cout << "1. View My Profile, Room & Pending Fines\n";
        cout << "2. Apply for Leave\n";
        cout << "3. Submit a Maintenance Complaint\n";
        cout << "4. Track My Leaves & Repair Tickets\n";
        cout << "0. Logout to Main Menu\n";
        cout << "Select option: ";

        if (!(cin >> choice)) {
            clearBadInput();
            cout << "Invalid input. Enter a number (0-4).\n";
            continue;
        }

        switch (choice) {
            case 1:
                viewStudentProfile(activeStudent);
                break;
            case 2:
                applyForLeave(activeStudent, leaves, leaveCount);
                break;
            case 3:
                submitComplaint(activeStudent, tickets, ticketCount);
                break;
            case 4:
                trackMyRequests(activeStudent, tickets, ticketCount, leaves, leaveCount);
                break;
            case 0:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid option. Choose 0-4.\n";
        }
    } while (choice != 0);
}