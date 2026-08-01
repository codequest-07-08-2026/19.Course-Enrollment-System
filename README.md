# Course Enrollment System

## Project Overview

The Course Enrollment System is a lightweight, console-based application
that helps a small training institute manage student enrollments. It
allows staff to enroll students into courses, review the full list of
enrollments, drop enrollments that are no longer needed, and quickly look
up which students are enrolled in a particular course.

The project is intentionally simple — no database or external dependencies
are required. All enrollment records are kept in memory for the duration
of the program's execution, making it easy to run, read, and extend.

The same application logic has been implemented in three languages:

- **Java** — `java/Main.java`
- **Python** — `python/main.py`
- **C** — `c/main.c`

All three versions expose an identical menu-driven interface and behave the
same way for the same sequence of inputs.

## Existing Features

1. **Enroll Student** — Enroll a student into a course by entering the
   student name, course name, course code, semester, and number of
   credits. Each enrollment is automatically assigned a unique
   Enrollment ID.
2. **View All Enrollments** — Display every enrollment currently stored
   in the system, along with a summary of active enrollments.
3. **Drop Enrollment** — Drop an existing enrollment using its
   Enrollment ID. Dropped enrollments remain visible in the list with an
   updated status.
4. **View Enrollments By Course** — Look up all active enrollments for a
   specific course.
5. **Exit** — Close the application.

## How to Run

### Java
```bash
cd java
javac Main.java
java Main
```

### Python
```bash
cd python
python3 main.py
```

### C
```bash
cd c
gcc main.c -o course_enrollment_system
./course_enrollment_system
```

## Rules

- Do not rename existing files, functions, or the repository folder
  structure.
- You may use any text editor or IDE of your choice to complete the task.
- Only the language folder you have chosen to work in will be evaluated.
- Your final submission must compile/run without errors using the commands
  listed above.
- You are free to add helper functions, but the existing menu options and
  their behavior should remain intact unless the task specifically asks
  you to change them.
- Read `problem.md` carefully before you start.
