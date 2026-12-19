#include "hostel.h"

/* Global shared settings accessed via 'extern' in other source files */
const char HOSTEL_NAME[] = "Government College Men's & Women's Hostel";
float DEFAULT_BASE_FEE = 15000.0f;
float AC_EXTRA_FEE = 5000.0f;
float MESS_FEE_PER_SEM = 12000.0f;
int MAX_STUDENTS_LIMIT = MAX_STUDENTS;

int main(void) {
    Student students[MAX_STUDENTS];
    Room rooms[MAX_ROOMS];
    HostelFee feeRecord;
    int studentCount = 0;
    int roomCount = 0;
    int choice = 0;

    /* Initialize default rooms and try loading saved records */
    initRooms(rooms, &roomCount);
    loadData(students, &studentCount, rooms, &roomCount);

    while (1) {
        printf("\n==================================================\n");
        printf("  %s\n", HOSTEL_NAME);
        printf("==================================================\n");
        printf("1. Register New Student\n");
        printf("2. Allocate Room to Student\n");
        printf("3. Vacate Room (Check-out)\n");
        printf("4. Calculate Hostel Fee\n");
        printf("5. View Hostel Status Report\n");
        printf("6. Save & Exit\n");
        printf("--------------------------------------------------\n");
        printf("Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); /* Clear bad input */
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                registerStudent(students, &studentCount);
                break;
            case 2:
                allocateRoom(students, studentCount, rooms, roomCount);
                break;
            case 3:
                vacateRoom(students, studentCount, rooms, roomCount);
                break;
            case 4:
                calculateHostelFee(students, studentCount, rooms, roomCount, &feeRecord);
                break;
            case 5:
                displayReport(students, studentCount, rooms, roomCount);
                break;
            case 6:
                saveData(students, studentCount, rooms, roomCount);
                printf("Thank you! All records saved safely. Goodbye.\n");
                return 0;
            default:
                printf("Please choose a valid option between 1 and 6.\n");
        }
    }

    return 0;
}
