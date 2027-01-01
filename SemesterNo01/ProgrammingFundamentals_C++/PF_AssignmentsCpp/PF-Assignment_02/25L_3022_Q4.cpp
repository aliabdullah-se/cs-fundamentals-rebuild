#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    // Displaying the title of the program
    cout << "=================================" << endl;
    cout << "|This is a simple Sgpa Calculator|" << endl;
    cout << "=================================" << endl;
    cout << "\nDeveloped by: Ali Abdullah 25L-3022" << endl;
    cout << "=================================" << endl;
    cout << "\n This Program Uses the Following Formula for the sgpa calculation" << endl;
    cout << "|-----------------------------------------------------------------------|" << endl;
    cout << " SGPA = Sum(gradePoint x creditHours) / Sum(Total number of Credit Hours)" << endl;
    cout << "|-----------------------------------------------------------------------|" << endl;

    // Grades Table For reference
    cout << "\nGrades Table For Reference:" << endl;
    cout << "|--------------------------------|" << endl;
    cout << "| Letter Grade | Grade Points    |" << endl;
    cout << "|--------------|-----------------|" << endl;
    cout << "|      A+      |      4.00       |" << endl;
    cout << "|      A       |      4.00       |" << endl;
    cout << "|      A-      |      3.67       |" << endl;
    cout << "|      B+      |      3.33       |" << endl;
    cout << "|      B       |      3.00       |" << endl;
    cout << "|      B-      |      2.67       |" << endl;
    cout << "|      C+      |      2.33       |" << endl;
    cout << "|      C       |      2.00       |" << endl;
    cout << "|      C-      |      1.67       |" << endl;
    cout << "|      D+      |      1.33       |" << endl;
    cout << "|      D       |      1.00       |" << endl;
    cout << "|      D-      |      0.67       |" << endl;
    cout << "|      F       |      0.00       |" << endl;
    cout << "|--------------------------------|" << endl;

    // Asking the user for how many courses
    int numCourses;
    cout << "\nHow many courses are you taking this semester? ";
    if (!(cin >> numCourses) || numCourses <= 0)
    {
        cerr << "Enter a positive number of courses.\n";
        return 1;
    }

    // Variables declaration
    double gradePoint, creditHour, totalGradePoints = 0, totalCreditHours = 0, sgpa;

    cout << "\nEnter the Grade Points and Credit Hours for " << numCourses
         << " Courses:" << endl;
    cout << "|--------------------------------------------------------------|" << endl;

    // Looping to input data for each course
    for (int i = 0; i < numCourses; ++i)
    {
        cout << "\nCourse " << i + 1 << " - Grade Points (e.g., A+ = 4.00, B+ = 3.33): ";
        if (!(cin >> gradePoint) || !(gradePoint >= 0 && gradePoint <= 4))
        {
            cerr << "Grade points must be between 0 and 4.\n";
            return 1;
        }

        cout << "Course " << i + 1 << " - Credit Hours (e.g., 1, 2, 3): ";
        if (!(cin >> creditHour) || !isfinite(creditHour) || creditHour <= 0)
        {
            cerr << "Credit hours must be positive.\n";
            return 1;
        }

        // Weight each course by its credit hours before dividing by the credits attempted.
        totalGradePoints += (gradePoint * creditHour);
        totalCreditHours += creditHour;
    }

    // Individual finite inputs can still produce an infinite product or sum. Validate both
    // totals before computing the ratio.
    if (!isfinite(totalGradePoints) || !isfinite(totalCreditHours))
    {
        cerr << "The credit totals are too large to calculate SGPA.\n";
        return 1;
    }
    sgpa = totalGradePoints / totalCreditHours;

    // Display Results
    cout << "\n|--------------------------|" << endl;
    cout << "Your Results are as follows" << endl;
    cout << "|--------------------------|" << endl;

    cout << "\nTotal Grade Points = " << totalGradePoints << endl;
    cout << "Total Credit Hours = " << totalCreditHours << endl;
    cout << "|----------------------------------|" << endl;

    cout << "\nYour SGPA is = " << sgpa << endl;
    cout << "|----------------------------------|" << endl;

    cout << "\nThank You for using this Program!" << endl;

    return 0;
}