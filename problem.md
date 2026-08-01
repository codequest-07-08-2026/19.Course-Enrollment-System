# Problem Statement

## Task

You have been given a working Course Enrollment System console
application. Your job is to:

1. Explore the existing codebase in the language of your choice
   (Java, Python, or C).
2. Test the application thoroughly by running it with different inputs.
3. Identify and fix any issues you find while doing so.
4. Implement the new feature described below.
5. Make sure the application continues to compile/run cleanly and that
   all existing menu options keep working as expected.

## New Feature Request

Add a **"Search Enrollment by Student Name"** option to the application.

- Add a new menu option (renumber the "Exit" option so it remains last).
- When selected, the program should prompt the user to enter a student
  name (or part of a student name).
- The search should be **case-insensitive** and should match if the
  entered text appears anywhere in the student's name (a "contains"
  style match), not just at the start.
- Only enrollments with status `Active` should be included in the
  results.
- For every matching enrollment, print the Enrollment ID, Course Name,
  Course Code, and Semester — following the same output style already
  used elsewhere in the application.
- If no enrollments match, print a clear message indicating that no
  matching enrollments were found.

## Expected Behaviour

- The new option must be reachable from the main menu, and the menu must
  still make sense (numbering, "Exit" still works, etc.).
- Searching should not crash the program, regardless of how many
  enrollments currently exist or what text is entered.
- The feature must work consistently with the rest of the application —
  it should use the same in-memory enrollment data that the other menu
  options already operate on.

## Input Format

- All input is read from the console, one value per line, in the order
  the program prompts for it (this matches the existing menu options).
- When using the new search feature, the program will prompt once for a
  search term (a text string).

## Output Format

- Follow the formatting style already used by the existing
  "View Enrollments By Course" option for consistency:

```
ID: <id> | Course: <course_name> | Code: <course_code> | Semester: <semester>
```

- If there are no matches, print:

```
No enrollments found for this student.
```

## Example

```
===== Course Enrollment System =====
1. Enroll Student
2. View All Enrollments
3. Drop Enrollment
4. View Enrollments By Course
5. Search Enrollment by Student Name
6. Exit
Enter your choice: 5
Enter Student Name: ma

----- Enrollments for 'ma' -----
ID: 1 | Course: Data Structures | Code: CS201 | Semester: Fall 2026
-----------------------------------
```

Refer to `sample_input.txt` and `sample_output.txt` for a full example
run of the application as currently provided (before the new feature is
added).
