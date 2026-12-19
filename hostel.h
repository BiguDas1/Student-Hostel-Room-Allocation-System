#ifndef HOSTEL_H
#define HOSTEL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_ROOMS 20

/* Union to store alternative guardian contact details (shared memory) */
typedef union {
    char mobile[15];
    char landline[15];
} GuardianContact;

/* Structure 1: Student details */
typedef struct {
    int id;
    char name[50];
    char department[30];
    int contactType;            /* 1 = Mobile, 2 = Landline */
    GuardianContact contact;    /* Union usage with tag */
    int roomNumber;             /* -1 if not yet allocated */
    int isActive;               /* 1 = Registered, 0 = Vacated/Inactive */
} Student;

/* Structure 2: Room details */
typedef struct {
    int roomNumber;
    int capacity;
    int occupied;
    int isAC;                   /* 1 = AC Room, 0 = Non-AC Room */
} Room;

/* Structure 3: Hostel Fee details */
typedef struct {
    int studentId;
    float baseFee;
    float acCharge;
    float messFee;
    float totalFee;
} HostelFee;

/* Extern shared configuration variables (defined in config.c) */
extern const char HOSTEL_NAME[];
extern float DEFAULT_BASE_FEE;
extern float AC_EXTRA_FEE;
extern float MESS_FEE_PER_SEM;
extern int MAX_STUDENTS_LIMIT;

/* Member 1 Function Prototypes */
void registerStudent(Student *students, int *studentCount);
void showStudentContact(const Student *s);
void saveData(const Student *students, int studentCount, const Room *rooms, int roomCount);
void loadData(Student *students, int *studentCount, Room *rooms, int *roomCount);

/* Member 2 Function Prototypes */
void initRooms(Room *rooms, int *roomCount);
void allocateRoom(Student *students, int studentCount, Room *rooms, int roomCount);
void vacateRoom(Student *students, int studentCount, Room *rooms, int roomCount);
void calculateHostelFee(const Student *students, int studentCount, const Room *rooms, int roomCount, HostelFee *feeOut);
void displayReport(const Student *students, int studentCount, const Room *rooms, int roomCount);

#endif
