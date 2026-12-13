#ifndef STUDENT_H
#define STUDENT_H

#include "config.h"

// Main menu function for the Student Portal
void runStudentPortal(Student* activeStudent,
                      Ticket tickets[], int& ticketCount,
                      LeaveRequest leaves[], int& leaveCount);

#endif