/*
 * Course Enrollment System
 *
 * A simple console-based application that allows a training institute
 * to manage student enrollments into courses. Enrollment records are
 * stored in memory for the duration of the program's execution.
 *
 * Supported operations:
 *   1. Enroll Student
 *   2. View All Enrollments
 *   3. Drop Enrollment
 *   4. View Enrollments By Course
 *   5. Exit
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENROLLMENTS 10
#define INPUT_LEN 100
#define STATUS_LEN 20

/* Parallel arrays used to store enrollment records. */
int ids[MAX_ENROLLMENTS];
char *studentNames[MAX_ENROLLMENTS];
char *courseNames[MAX_ENROLLMENTS];
char *courseCodes[MAX_ENROLLMENTS];
char *semesters[MAX_ENROLLMENTS];
int credits[MAX_ENROLLMENTS];
char statuses[MAX_ENROLLMENTS][STATUS_LEN];

/* Number of enrollments currently stored. */
int count = 0;

/* Counter used to generate unique enrollment IDs. */
int nextId = 1;

/*
 * Reads a line of text from stdin into buffer, stripping the
 * trailing newline character if present.
 */
void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        int len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        buffer[0] = '\0';
    }
}

/*
 * Reads a single integer value from the console.
 * Returns 0 if the input could not be parsed as an integer.
 */
int readInt() {
    char buffer[INPUT_LEN];
    readLine(buffer, sizeof(buffer));
    return atoi(buffer);
}

/*
 * Allocates a heap copy of the given string.
 */
char *duplicateString(const char *source) {
    char *copy = (char *) malloc(strlen(source) + 1);
    if (copy != NULL) {
        strcpy(copy, source);
    }
    return copy;
}

/*
 * Prints the main menu options to the console.
 */
void printMenu() {
    printf("\n");
    printf("===== Course Enrollment System =====\n");
    printf("1. Enroll Student\n");
    printf("2. View All Enrollments\n");
    printf("3. Drop Enrollment\n");
    printf("4. View Enrollments By Course\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

/*
 * Prompts the user for enrollment details and stores a new
 * enrollment record, provided there is still room available.
 */
void enrollStudent() {
    char buffer[INPUT_LEN];

    if (count <= MAX_ENROLLMENTS) {
        printf("Enter Student Name: ");
        readLine(buffer, sizeof(buffer));
        char *studentName = duplicateString(buffer);

        printf("Enter Course Name: ");
        readLine(buffer, sizeof(buffer));
        char *courseName = duplicateString(buffer);

        printf("Enter Course Code: ");
        readLine(buffer, sizeof(buffer));
        char *courseCode = duplicateString(buffer);

        printf("Enter Semester: ");
        readLine(buffer, sizeof(buffer));
        char *semester = duplicateString(buffer);

        printf("Enter Credits: ");
        int credit = readInt();

        ids[count] = nextId;
        studentNames[count] = studentName;
        courseNames[count] = courseName;
        courseCodes[count] = courseCode;
        semesters[count] = semester;
        credits[count] = credit;
        strcpy(statuses[count], "Active");

        printf("Student enrolled successfully! Enrollment ID: %d\n", nextId);

        nextId++;
        count++;
    } else {
        printf("Enrollment list is full. Cannot add more enrollments.\n");
    }
}

/*
 * Displays every enrollment currently stored in the system, followed
 * by a short summary.
 */
void viewAllEnrollments() {
    printf("\n----- All Enrollments -----\n");

    if (count == 0) {
        printf("No enrollments found.\n");
    } else {
        for (int i = 0; i < count; i++) {
            printf("ID: %d | Student: %s | Course: %s | Code: %s | Semester: %s "
                   "| Credits: %d | Status: %s\n",
                   ids[i], studentNames[i], courseNames[i], courseCodes[i], semesters[i],
                   credits[i], statuses[i]);
        }
    }
    printf("-----------------------------\n");

    int totalActive = 0;
    for (int i = 1; i < count; i++) {
        if (strcmp(statuses[i], "Active") == 0) {
            totalActive++;
        }
    }
    printf("Total Active Enrollments: %d\n", totalActive);

    int nameLen = strlen(studentNames[0]);
    char upperName[INPUT_LEN];
    for (int i = 0; i < nameLen; i++) {
        upperName[i] = toupper(studentNames[0][i]);
    }
    upperName[nameLen] = '\0';

    printf("Latest Enrollment: %s in %s (%s)\n", upperName, courseNames[0], courseCodes[0]);
}

/*
 * Drops an existing enrollment based on the Enrollment ID entered by
 * the user. The enrollment stays in the list with an updated status
 * rather than being removed entirely.
 */
void dropEnrollment() {
    printf("Enter Enrollment ID to drop: ");
    int id = readInt();

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (ids[i] == id) {
            strcpy(statuses[i], "Dropped");
            found = 1;
            break;
        }
    }

    if (found) {
        printf("Enrollment dropped successfully.\n");
    } else {
        printf("Enrollment not found.\n");
    }
}

/*
 * Displays all active enrollments for a given course.
 */
void viewEnrollmentsByCourse() {
    char courseName[INPUT_LEN];
    printf("Enter Course Name: ");
    readLine(courseName, sizeof(courseName));

    printf("\n----- Enrollments for %s -----\n", courseName);

    int found = 0;
    int searchLen = strlen(courseName);
    for (int i = 0; i < count; i++) {
        if (strncmp(courseNames[i], courseName, searchLen) == 0 &&
            strcmp(statuses[i], "Active") == 0) {
            printf("ID: %d | Student: %s | Code: %s | Semester: %s\n",
                   ids[i], studentNames[i], courseCodes[i], semesters[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No enrollments found for this course.\n");
    }
    printf("-----------------------------------\n");
}

int main() {
    int choice;

    printf("Welcome to the Course Enrollment System!\n");

    do {
        printMenu();
        choice = readInt();

        switch (choice) {
            case 1:
                enrollStudent();
                break;
            case 2:
                viewAllEnrollments();
                break;
            case 3:
                dropEnrollment();
                break;
            case 4:
                viewEnrollmentsByCourse();
                break;
            case 5:
                printf("Thank you for using Course Enrollment System.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
