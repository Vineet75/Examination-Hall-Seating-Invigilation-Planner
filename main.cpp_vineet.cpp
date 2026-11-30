#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

const int MAX_HALLS = 10;
const int MAX_STUDENTS = 200;
const int MAX_ROWS = 20;
const int MAX_COLS = 20;
const int STUDENTS_PER_INVIGILATOR = 30;

class Student {
public:
    int rollNo;
    string name;
    string subject;

    Student() {
        rollNo = 0;
        name = "";
        subject = "";
    }

    Student(int roll, string studentName, string studentSubject) {
        rollNo = roll;
        name = studentName;
        subject = studentSubject;
    }
};

class Hall {
public:
    string hallName;
    int rows;
    int columns;
    string seats[MAX_ROWS][MAX_COLS];
    string subjectAtSeat[MAX_ROWS][MAX_COLS];
    int studentsInHall;

    Hall() {
        hallName = "";
        rows = 0;
        columns = 0;
        studentsInHall = 0;
    }

    Hall(string name, int r, int c) {
        hallName = name;
        rows = r;
        columns = c;
        studentsInHall = 0;

        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                seats[i][j] = "----";
                subjectAtSeat[i][j] = "";
            }
        }
    }

    int capacity() {
        return rows * columns;
    }

    void addStudent(int r, int c, Student student) {
        seats[r][c] = to_string(student.rollNo) + " - " + student.name;
        subjectAtSeat[r][c] = student.subject;
        studentsInHall++;
    }

    void showHall(ostream &out) {
        out << "\n" << hallName << " (" << studentsInHall
            << " students, capacity " << capacity() << ")\n";

        for (int i = 0; i < rows; i++) {
            out << "Row " << i + 1 << ": ";
            for (int j = 0; j < columns; j++) {
                out << "[" << setw(14) << left << seats[i][j] << "] ";
            }
            out << "\n";
        }

        int invigilators = (studentsInHall + STUDENTS_PER_INVIGILATOR - 1)
                           / STUDENTS_PER_INVIGILATOR;
        out << "Invigilators required: " << invigilators << "\n";
    }
};

class SeatingPlanner {
public:
    static int totalSeated;
};

int SeatingPlanner::totalSeated = 0;

int main() {
    Student students[MAX_STUDENTS];
    Hall halls[MAX_HALLS];
    bool allocated[MAX_STUDENTS] = {false};

    int numberOfHalls, numberOfStudents;

    cout << "============================================\n";
    cout << "   EXAMINATION HALL SEATING PLANNER\n";
    cout << "============================================\n";

    try {
        cout << "\nEnter number of examination halls: ";
        cin >> numberOfHalls;

        if (cin.fail() || numberOfHalls <= 0 || numberOfHalls > MAX_HALLS) {
            throw runtime_error("Invalid number of halls.");
        }

        int totalCapacity = 0;

        for (int i = 0; i < numberOfHalls; i++) {
            string name;
            int rows, columns;

            cout << "\nEnter name of Hall " << i + 1 << ": ";
            cin >> ws;
            getline(cin, name);

            cout << "Enter number of rows: ";
            cin >> rows;
            cout << "Enter number of columns: ";
            cin >> columns;

            if (cin.fail() || rows <= 0 || columns <= 0 ||
                rows > MAX_ROWS || columns > MAX_COLS) {
                throw runtime_error("Invalid hall dimensions. Maximum is 20 x 20.");
            }

            halls[i] = Hall(name, rows, columns);
            totalCapacity += halls[i].capacity();
        }

        cout << "\nEnter total number of students: ";
        cin >> numberOfStudents;

        if (cin.fail() || numberOfStudents <= 0 ||
            numberOfStudents > MAX_STUDENTS) {
            throw runtime_error("Invalid number of students. Maximum is 200.");
        }

        if (totalCapacity < numberOfStudents) {
            throw runtime_error("Total hall capacity is less than the number of students.");
        }

        cout << "\nEnter student details:\n";
        for (int i = 0; i < numberOfStudents; i++) {
            int roll;
            string name, subject;

            cout << "\nStudent " << i + 1 << "\n";
            cout << "Roll number: ";
            cin >> roll;

            cout << "Name: ";
            cin >> ws;
            getline(cin, name);

            cout << "Subject: ";
            getline(cin, subject);

            if (roll <= 0 || name.empty() || subject.empty()) {
                throw runtime_error("Student details cannot be empty or invalid.");
            }

            students[i] = Student(roll, name, subject);
        }

        // Fill seats row-wise. The subject beside a student must be different.
        for (int h = 0; h < numberOfHalls; h++) {
            for (int r = 0; r < halls[h].rows; r++) {
                for (int c = 0; c < halls[h].columns; c++) {
                    int selected = -1;

                    for (int s = 0; s < numberOfStudents; s++) {
                        if (!allocated[s]) {
                            if (c == 0 ||
                                students[s].subject != halls[h].subjectAtSeat[r][c - 1]) {
                                selected = s;
                                break;
                            }
                        }
                    }

                    // If no suitable student is available, leave this seat empty.
                    if (selected != -1) {
                        halls[h].addStudent(r, c, students[selected]);
                        allocated[selected] = true;
                        SeatingPlanner::totalSeated++;
                    }
                }
            }
        }

        if (SeatingPlanner::totalSeated != numberOfStudents) {
            throw runtime_error(
                "All students could not be seated while following the same-subject rule. "
                "Try changing the student order or hall layout."
            );
        }

        cout << "\n\n=============== FINAL SEATING PLAN ===============\n";
        for (int i = 0; i < numberOfHalls; i++) {
            halls[i].showHall(cout);
        }

        cout << "\nTotal students seated: " << SeatingPlanner::totalSeated << "\n";

        ofstream report("seating_report.txt");
        if (!report) {
            throw runtime_error("Could not create the report file.");
        }

        report << "EXAMINATION HALL SEATING REPORT\n";
        report << "================================\n";
        for (int i = 0; i < numberOfHalls; i++) {
            halls[i].showHall(report);
        }
        report << "\nTotal students seated: " << SeatingPlanner::totalSeated << "\n";
        report.close();

        cout << "\nReport saved successfully in seating_report.txt\n";
    }
    catch (const exception &e) {
        cout << "\nERROR: " << e.what() << "\n";
        cout << "Please check the entered details and run the program again.\n";
    }

    return 0;
}
