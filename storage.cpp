#include "storage.h"
#include <fstream>

// Loads data from .txt files into our arrays when the program starts
void loadSystemData(int roomGrid[][ROOMS_PER_FLOOR],
                    Student students[], int& studentCount,
                    Ticket tickets[], int& ticketCount,
                    LeaveRequest leaves[], int& leaveCount) {

    // 1. Load 2D Room Grid (2 floors x 5 rooms)
    ifstream roomFile(ROOMS_FILE);
    if (roomFile.is_open()) {
        for (int f = 0; f < FLOORS; f++) {
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                roomFile >> roomGrid[f][r];
            }
        }
        roomFile.close();
    } else {
        // First time running: set all 10 rooms to 0 (vacant)
        for (int f = 0; f < FLOORS; f++) {
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                roomGrid[f][r] = 0;
            }
        }
    }

    // 2. Load 1D Student Array
    studentCount = 0;
    ifstream studentFile(STUDENTS_FILE);
    if (studentFile.is_open()) {
        if (studentFile >> studentCount) {
            studentFile.ignore(); // Move to the next line
            for (int i = 0; i < studentCount && i < MAX_STUDENTS; i++) {
                studentFile >> students[i].id;
                studentFile.ignore();
                getline(studentFile, students[i].name);
                getline(studentFile, students[i].password);
                studentFile >> students[i].floor >> students[i].room >> students[i].dues;
                studentFile.ignore();
                getline(studentFile, students[i].fineReason);
            }
        }
        studentFile.close();
    }

    // 3. Load 1D Maintenance Tickets Array
    ticketCount = 0;
    ifstream ticketFile(TICKETS_FILE);
    if (ticketFile.is_open()) {
        if (ticketFile >> ticketCount) {
            ticketFile.ignore();
            for (int i = 0; i < ticketCount && i < MAX_TICKETS; i++) {
                ticketFile >> tickets[i].ticketId >> tickets[i].studentId >> tickets[i].repairCost;
                ticketFile.ignore();
                getline(ticketFile, tickets[i].issue);
                getline(ticketFile, tickets[i].status);
            }
        }
        ticketFile.close();
    }

    // 4. Load 1D Leave Requests Array
    leaveCount = 0;
    ifstream leaveFile(LEAVES_FILE);
    if (leaveFile.is_open()) {
        if (leaveFile >> leaveCount) {
            leaveFile.ignore();
            for (int i = 0; i < leaveCount && i < MAX_LEAVES; i++) {
                leaveFile >> leaves[i].leaveId >> leaves[i].studentId >> leaves[i].days;
                leaveFile.ignore();
                getline(leaveFile, leaves[i].reason);
                getline(leaveFile, leaves[i].status);
            }
        }
        leaveFile.close();
    }
}

// Saves all arrays back into .txt files before the program closes
void saveSystemData(int roomGrid[][ROOMS_PER_FLOOR],
                    Student students[], int studentCount,
                    Ticket tickets[], int ticketCount,
                    LeaveRequest leaves[], int leaveCount) {

    // 1. Save 2D Room Grid
    ofstream roomFile(ROOMS_FILE);
    if (roomFile.is_open()) {
        for (int f = 0; f < FLOORS; f++) {
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                roomFile << roomGrid[f][r] << " ";
            }
            roomFile << "\n";
        }
        roomFile.close();
    }

    // 2. Save 1D Student Array
    ofstream studentFile(STUDENTS_FILE);
    if (studentFile.is_open()) {
        studentFile << studentCount << "\n";
        for (int i = 0; i < studentCount; i++) {
            studentFile << students[i].id << "\n";
            studentFile << students[i].name << "\n";
            studentFile << students[i].password << "\n";
            studentFile << students[i].floor << " "
                        << students[i].room << " "
                        << students[i].dues << "\n";
            studentFile << students[i].fineReason << "\n";
        }
        studentFile.close();
    }

    // 3. Save 1D Maintenance Tickets Array
    ofstream ticketFile(TICKETS_FILE);
    if (ticketFile.is_open()) {
        ticketFile << ticketCount << "\n";
        for (int i = 0; i < ticketCount; i++) {
            ticketFile << tickets[i].ticketId << " "
                       << tickets[i].studentId << " "
                       << tickets[i].repairCost << "\n";
            ticketFile << tickets[i].issue << "\n";
            ticketFile << tickets[i].status << "\n";
        }
        ticketFile.close();
    }

    // 4. Save 1D Leave Requests Array
    ofstream leaveFile(LEAVES_FILE);
    if (leaveFile.is_open()) {
        leaveFile << leaveCount << "\n";
        for (int i = 0; i < leaveCount; i++) {
            leaveFile << leaves[i].leaveId << " "
                       << leaves[i].studentId << " "
                       << leaves[i].days << "\n";
            leaveFile << leaves[i].reason << "\n";
            leaveFile << leaves[i].status << "\n";
        }
        leaveFile.close();
    }
}