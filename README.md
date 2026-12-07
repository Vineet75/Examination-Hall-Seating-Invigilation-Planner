# Examination Hall Seating & Invigilation Planner

## Project Overview
The Examination Hall Seating & Invigilation Planner is a C++ based project designed to manage student seating arrangements in examination halls.

It automatically allocates seats to students according to hall capacity and ensures that students appearing for the same subject are not seated beside each other in the same row.

It also calculates the number of invigilators required for each examination hall and generates a seating report in a text file.

## Objectives
- To automate the examination hall seating arrangement.
- To avoid seating students of the same subject next to each other.
- To manage multiple examination halls.
- To calculate the required number of invigilators.
- To generate a seating report automatically.

## Technologies Used
- Programming Language: C++
- Compiler: GCC / MinGW
- IDE: Visual Studio Code
- Concepts: Object-Oriented Programming (OOP)

## OOP Concepts Used

1. **Classes and Objects:** Student, Hall and SeatingPlanner classes are used.
2. **Constructors:** Used to initialize student and hall details.
3. **Encapsulation:** Data and related functions are grouped inside classes.
4. **Static Data Member:** Used to maintain the total number of students seated.
5. **Exception Handling:** Try-catch and throw are used to handle invalid inputs.
6. **File Handling:** Used to save the final seating arrangement in a text file.

## Main Features

- Multiple examination hall management.
- Student details entry (Roll Number, Name and Subject).
- Automatic seat allocation.
- Same-subject adjacent seating restriction within a row.
- Automatic hall capacity calculation.
- Invigilator requirement calculation.
- Input validation and error handling.
- Automatic report generation.

## Project Limitations

- Maximum 10 examination halls.
- Maximum 200 students.
- Maximum hall size: 20 rows × 20 columns.
- One invigilator is required for every 30 students.
- The seating algorithm may not find an arrangement for every possible student order.

## How to Run the Project

1. Install a C++ compiler (GCC/MinGW).
2. Open the project folder in Visual Studio Code.
3. Open the terminal.
4. Compile the program using:

```bash
g++ main.cpp -o seating
```

5. Run the program:

```bash
.\seating.exe
```

## Output

The program displays:
- Examination hall details.
- Student seating arrangement.
- Number of students in each hall.
- Hall capacity.
- Required number of invigilators.
- Total students successfully seated.

It also generates a file named:

`seating_report.txt`

This file contains the final examination hall seating report.

## Conclusion

This project provides a simple and effective way to manage examination hall seating arrangements. It reduces manual work, helps avoid same-subject adjacent seating within rows, and calculates invigilation requirements automatically.

---
**Project Name:** Examination Hall Seating & Invigilation Planner  
**Language:** C++  
**Project Type:** OOPS Lab Project