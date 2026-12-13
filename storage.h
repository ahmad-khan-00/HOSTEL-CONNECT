#ifndef STORAGE_H
#define STORAGE_H

#include "config.h"

// Functions to load and save all hostel data using files
void loadSystemData(int roomGrid[][ROOMS_PER_FLOOR],
                    Student students[], int& studentCount,
                    Ticket tickets[], int& ticketCount,
                    LeaveRequest leaves[], int& leaveCount);

void saveSystemData(int roomGrid[][ROOMS_PER_FLOOR],
                    Student students[], int studentCount,
                    Ticket tickets[], int ticketCount,
                    LeaveRequest leaves[], int leaveCount);

#endif