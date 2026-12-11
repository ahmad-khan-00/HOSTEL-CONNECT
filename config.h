#ifndef CONFIG_H
#define CONFIG_H

#include <iostream>
#include <string>

using namespace std;

// Hostel & Array Capacity Constants (2 Floors x 5 Single Rooms = 10 Students)
const int FLOORS = 2;
const int ROOMS_PER_FLOOR = 5;
const int MAX_STUDENTS = 10;
const int MAX_TICKETS = 20;
const int MAX_LEAVES = 20;

// Default Staff Credentials
const string WARDEN_USER = "warden";
const string WARDEN_PASS = "admin123";
const string MAINT_USER  = "maint";
const string MAINT_PASS  = "fix123";

// Persistent File Names
const string ROOMS_FILE    = "rooms.txt";
const string STUDENTS_FILE = "students.txt";
const string TICKETS_FILE  = "tickets.txt";
const string LEAVES_FILE   = "leaves.txt";

// 1. Student Profile, Room & Fines
struct Student {
    int id;             // GIKI Reg # (e.g., 2026076)
    string name;
    string password;
    int floor;          // 0-indexed (-1 if unassigned)
    int room;           // 0-indexed (-1 if unassigned)
    double dues;        // Pending discipline/hostel fines
    string fineReason;
};

// 2. Student Leave Application
struct LeaveRequest {
    int leaveId;
    int studentId;
    string reason;
    int days;
    string status;      // "Pending", "Approved", "Rejected"
};

// 3. Maintenance Complaint & Expense Log
struct Ticket {
    int ticketId;
    int studentId;
    string issue;
    string status;      // "Open", "In-Progress", "Resolved"
    double repairCost;  // Logged by Maintenance Staff
};

// Shared Utility Function Prototypes (Implemented in utils.cpp)
void printBanner(string title);
int countEmptyRoomsRecursive(int grid[][ROOMS_PER_FLOOR], int floor, int room);
Student* findStudentById(Student students[], int count, int targetId);
void clearBadInput();

#endif