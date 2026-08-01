import java.util.Scanner;

/**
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
public class Main {

    // Maximum number of enrollments the system can hold at once.
    static final int MAX_ENROLLMENTS = 10;

    // Parallel arrays used to store enrollment records.
    static int[] ids = new int[MAX_ENROLLMENTS];
    static String[] studentNames = new String[MAX_ENROLLMENTS];
    static String[] courseNames = new String[MAX_ENROLLMENTS];
    static String[] courseCodes = new String[MAX_ENROLLMENTS];
    static String[] semesters = new String[MAX_ENROLLMENTS];
    static int[] credits = new int[MAX_ENROLLMENTS];
    static String[] statuses = new String[MAX_ENROLLMENTS];

    // Number of enrollments currently stored.
    static int count = 0;

    // Counter used to generate unique enrollment IDs.
    static int nextId = 1;

    static Scanner scanner = new Scanner(System.in);

    public static void main(String[] args) {
        int choice;

        System.out.println("Welcome to the Course Enrollment System!");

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
                    System.out.println("Thank you for using Course Enrollment System.");
                    break;
                default:
                    System.out.println("Invalid choice. Please try again.");
            }
        } while (choice != 5);

        scanner.close();
    }

    /**
     * Prints the main menu options to the console.
     */
    static void printMenu() {
        System.out.println();
        System.out.println("===== Course Enrollment System =====");
        System.out.println("1. Enroll Student");
        System.out.println("2. View All Enrollments");
        System.out.println("3. Drop Enrollment");
        System.out.println("4. View Enrollments By Course");
        System.out.println("5. Exit");
        System.out.print("Enter your choice: ");
    }

    /**
     * Reads a single integer value from the console.
     * Returns -1 if the input could not be parsed as an integer.
     */
    static int readInt() {
        int value;
        try {
            value = Integer.parseInt(scanner.nextLine().trim());
        } catch (NumberFormatException e) {
            value = -1;
        }
        return value;
    }

    /**
     * Prompts the user for enrollment details and stores a new
     * enrollment record, provided there is still room available.
     */
    static void enrollStudent() {
        if (count <= MAX_ENROLLMENTS) {
            System.out.print("Enter Student Name: ");
            String studentName = scanner.nextLine().trim();

            System.out.print("Enter Course Name: ");
            String courseName = scanner.nextLine().trim();

            System.out.print("Enter Course Code: ");
            String courseCode = scanner.nextLine().trim();

            System.out.print("Enter Semester: ");
            String semester = scanner.nextLine().trim();

            System.out.print("Enter Credits: ");
            int credit = readInt();

            ids[count] = nextId;
            studentNames[count] = studentName;
            courseNames[count] = courseName;
            courseCodes[count] = courseCode;
            semesters[count] = semester;
            credits[count] = credit;
            statuses[count] = "Active";

            System.out.println("Student enrolled successfully! Enrollment ID: " + nextId);

            nextId++;
            count++;
        } else {
            System.out.println("Enrollment list is full. Cannot add more enrollments.");
        }
    }

    /**
     * Displays every enrollment currently stored in the system,
     * followed by a short summary.
     */
    static void viewAllEnrollments() {
        System.out.println();
        System.out.println("----- All Enrollments -----");

        if (count == 0) {
            System.out.println("No enrollments found.");
        } else {
            for (int i = 0; i < count; i++) {
                System.out.println("ID: " + ids[i] + " | Student: " + studentNames[i] +
                        " | Course: " + courseNames[i] + " | Code: " + courseCodes[i] +
                        " | Semester: " + semesters[i] + " | Credits: " + credits[i] +
                        " | Status: " + statuses[i]);
            }
        }
        System.out.println("-----------------------------");

        int totalActive = 0;
        for (int i = 1; i < count; i++) {
            if (statuses[i].equals("Active")) {
                totalActive++;
            }
        }
        System.out.println("Total Active Enrollments: " + totalActive);

        System.out.println("Latest Enrollment: " + studentNames[0].toUpperCase() +
                " in " + courseNames[0] + " (" + courseCodes[0] + ")");
    }

    /**
     * Drops an existing enrollment based on the Enrollment ID entered
     * by the user. The enrollment stays in the list with an updated
     * status rather than being removed entirely.
     */
    static void dropEnrollment() {
        System.out.print("Enter Enrollment ID to drop: ");
        int id = readInt();

        boolean found = false;
        for (int i = 0; i < count; i++) {
            if (ids[i] == id) {
                statuses[i] = "Dropped";
                found = true;
                break;
            }
        }

        if (found) {
            System.out.println("Enrollment dropped successfully.");
        } else {
            System.out.println("Enrollment not found.");
        }
    }

    /**
     * Displays all active enrollments for a given course.
     */
    static void viewEnrollmentsByCourse() {
        System.out.print("Enter Course Name: ");
        String courseName = scanner.nextLine().trim();

        System.out.println();
        System.out.println("----- Enrollments for " + courseName + " -----");

        boolean found = false;
        for (int i = 0; i < count; i++) {
            if (courseNames[i].startsWith(courseName) && statuses[i].equals("Active")) {
                System.out.println("ID: " + ids[i] + " | Student: " + studentNames[i] +
                        " | Code: " + courseCodes[i] + " | Semester: " + semesters[i]);
                found = true;
            }
        }

        if (!found) {
            System.out.println("No enrollments found for this course.");
        }
        System.out.println("-----------------------------------");
    }
}
