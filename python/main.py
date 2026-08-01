"""
Course Enrollment System

A simple console-based application that allows a training institute to
manage student enrollments into courses. Enrollment records are stored
in memory for the duration of the program's execution.

Supported operations:
    1. Enroll Student
    2. View All Enrollments
    3. Drop Enrollment
    4. View Enrollments By Course
    5. Exit
"""

# Maximum number of enrollments the system can hold at once.
MAX_ENROLLMENTS = 10

# Parallel lists used to store enrollment records.
ids = [None] * MAX_ENROLLMENTS
student_names = [None] * MAX_ENROLLMENTS
course_names = [None] * MAX_ENROLLMENTS
course_codes = [None] * MAX_ENROLLMENTS
semesters = [None] * MAX_ENROLLMENTS
credits = [None] * MAX_ENROLLMENTS
statuses = [None] * MAX_ENROLLMENTS

# Number of enrollments currently stored.
count = 0

# Counter used to generate unique enrollment IDs.
next_id = 1


def print_menu():
    """Prints the main menu options to the console."""
    print()
    print("===== Course Enrollment System =====")
    print("1. Enroll Student")
    print("2. View All Enrollments")
    print("3. Drop Enrollment")
    print("4. View Enrollments By Course")
    print("5. Exit")


def read_int(prompt):
    """Reads a single integer value from the console.

    Returns -1 if the input could not be parsed as an integer.
    """
    try:
        return int(input(prompt).strip())
    except ValueError:
        return -1


def enroll_student():
    """Prompts the user for enrollment details and stores a new
    enrollment record, provided there is still room available.
    """
    global count, next_id

    if count <= MAX_ENROLLMENTS:
        student_name = input("Enter Student Name: ").strip()
        course_name = input("Enter Course Name: ").strip()
        course_code = input("Enter Course Code: ").strip()
        semester = input("Enter Semester: ").strip()
        credit = read_int("Enter Credits: ")

        ids[count] = next_id
        student_names[count] = student_name
        course_names[count] = course_name
        course_codes[count] = course_code
        semesters[count] = semester
        credits[count] = credit
        statuses[count] = "Active"

        print(f"Student enrolled successfully! Enrollment ID: {next_id}")

        next_id += 1
        count += 1
    else:
        print("Enrollment list is full. Cannot add more enrollments.")


def view_all_enrollments():
    """Displays every enrollment currently stored in the system,
    followed by a short summary.
    """
    print()
    print("----- All Enrollments -----")

    if count == 0:
        print("No enrollments found.")
    else:
        for i in range(count):
            print(f"ID: {ids[i]} | Student: {student_names[i]} | Course: {course_names[i]} "
                  f"| Code: {course_codes[i]} | Semester: {semesters[i]} "
                  f"| Credits: {credits[i]} | Status: {statuses[i]}")

    print("-----------------------------")

    total_active = 0
    for i in range(1, count):
        if statuses[i] == "Active":
            total_active += 1
    print(f"Total Active Enrollments: {total_active}")

    print(f"Latest Enrollment: {student_names[0].upper()} in {course_names[0]} "
          f"({course_codes[0]})")


def drop_enrollment():
    """Drops an existing enrollment based on the Enrollment ID entered
    by the user. The enrollment stays in the list with an updated
    status rather than being removed entirely.
    """
    enrollment_id = read_int("Enter Enrollment ID to drop: ")

    found = False
    for i in range(count):
        if ids[i] == enrollment_id:
            statuses[i] = "Dropped"
            found = True
            break

    if found:
        print("Enrollment dropped successfully.")
    else:
        print("Enrollment not found.")


def view_enrollments_by_course():
    """Displays all active enrollments for a given course."""
    course_name = input("Enter Course Name: ").strip()

    print()
    print(f"----- Enrollments for {course_name} -----")

    found = False
    for i in range(count):
        if course_names[i].startswith(course_name) and statuses[i] == "Active":
            print(f"ID: {ids[i]} | Student: {student_names[i]} "
                  f"| Code: {course_codes[i]} | Semester: {semesters[i]}")
            found = True

    if not found:
        print("No enrollments found for this course.")
    print("-----------------------------------")


def main():
    """Entry point: runs the main menu loop until the user exits."""
    print("Welcome to the Course Enrollment System!")

    choice = 0
    while choice != 5:
        print_menu()
        choice = read_int("Enter your choice: ")

        if choice == 1:
            enroll_student()
        elif choice == 2:
            view_all_enrollments()
        elif choice == 3:
            drop_enrollment()
        elif choice == 4:
            view_enrollments_by_course()
        elif choice == 5:
            print("Thank you for using Course Enrollment System.")
        else:
            print("Invalid choice. Please try again.")


if __name__ == "__main__":
    main()
