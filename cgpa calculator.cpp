#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Function to convert letter grade to numeric grade points
double gradeToPoint(string grade) {
    if (grade == "A" || grade == "a") return 10.0;
    else if (grade == "B" || grade == "b") return 8.0;
    else if (grade == "C" || grade == "c") return 6.0;
    else if (grade == "D" || grade == "d") return 4.0;
    else if (grade == "E" || grade == "e") return 2.0;
    else return 0.0; // Fail
}

int main() {
    int semesters;
    cout << "Enter number of semesters: ";
    cin >> semesters;

    double overallGradePoints = 0;
    double overallCredits = 0;

    for (int sem = 1; sem <= semesters; sem++) {
        int numCourses;
        cout << "\nSemester " << sem << ":\n";
        cout << "Enter number of courses: ";
        cin >> numCourses;

        double totalCredits = 0, totalGradePoints = 0;

        for (int i = 1; i <= numCourses; i++) {
            string grade;
            double credit;
            cout << "\nCourse " << i << " Grade (A/B/C/D/E/F): ";
            cin >> grade;
            cout << "Credit Hours: ";
            cin >> credit;

            double points = gradeToPoint(grade);
            totalCredits += credit;
            totalGradePoints += points * credit;

            cout << "Grade Points for this course: " << points * credit << endl;
        }

        double semesterGPA = totalGradePoints / totalCredits;
        cout << fixed << setprecision(2);
        cout << "\nSemester " << sem << " GPA: " << semesterGPA << endl;

        // Add to overall calculation
        overallCredits += totalCredits;
        overallGradePoints += totalGradePoints;
    }

    double CGPA = overallGradePoints / overallCredits;
    cout << "\n==============================";
    cout << "\nFinal CGPA: " << CGPA << endl;
    cout << "==============================\n";

    return 0;
}
