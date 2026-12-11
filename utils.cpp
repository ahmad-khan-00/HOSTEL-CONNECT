#include "config.h"

// Pass-by-value: prints a clean console section header
void printBanner(string title) {
    cout << "\n========================================\n";
    cout << "  " << title << "\n";
    cout << "========================================\n";
}

// Genuine recursion: counts vacant rooms (0) across the 2x5 hostel grid
int countEmptyRoomsRecursive(int grid[][ROOMS_PER_FLOOR], int floor, int room) {
    if (floor >= FLOORS) {
        return 0; // Base case: both floors checked
    }
    if (room >= ROOMS_PER_FLOOR) {
        return countEmptyRoomsRecursive(grid, floor + 1, 0); // Next floor
    }
    int isVacant = (grid[floor][room] == 0) ? 1 : 0;
    return isVacant + countEmptyRoomsRecursive(grid, floor, room + 1);
}

// Pointer return + array passing: locates a student in memory by Reg #
Student* findStudentById(Student students[], int count, int targetId) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == targetId) {
            return &students[i];
        }
    }
    return nullptr;
}

// Clears invalid keyboard input so menus never enter an infinite loop
void clearBadInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}