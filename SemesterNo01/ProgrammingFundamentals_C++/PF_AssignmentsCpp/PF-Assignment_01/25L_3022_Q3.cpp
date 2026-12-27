#include <iostream>
#include <string>
using namespace std;

int main()
{
    float marks;
    // User will enter his marks obtained
    cout << "Enter your obtained marks percentage : ";
    if (!(cin >> marks) || !(marks >= 0 && marks <= 100))
    {
        cerr << "Enter a percentage between 0 and 100.\n";
        return 1;
    }
    // Condition to check the grade
    float gpa;
    string grade;

    // The upper limit is exclusive. For example, 89.5 stays in the band
    // starting at 86, while exactly 90 enters the top band.
    {
        if (marks >= 90)
        {
            gpa = 4.00;
            grade = "A+";
        }
        else if (marks >= 86 && marks < 90)
        {
            gpa = 4.00;
            grade = "A";
        }
        else if (marks >= 82 && marks < 86)
        {
            gpa = 3.67;
            grade = "A-";
        }
        else if (marks >= 78 && marks < 82)
        {
            gpa = 3.33;
            grade = "B+";
        }
        else if (marks >= 74 && marks < 78)
        {
            gpa = 3.00;
            grade = "B";
        }
        else if (marks >= 70 && marks < 74)
        {
            gpa = 2.67;
            grade = "B-";
        }
        else if (marks >= 66 && marks < 70)
        {
            gpa = 2.33;
            grade = "C+";
        }
        else if (marks >= 62 && marks < 66)
        {
            gpa = 2.00;
            grade = "C";
        }
        else if (marks >= 58 && marks < 62)
        {
            gpa = 1.67;
            grade = "C-";
        }
        else if (marks >= 54 && marks < 58)
        {
            gpa = 1.33;
            grade = "D+";
        }
        else if (marks >= 50 && marks < 54)
        {
            gpa = 1.00;
            grade = "D";
        }
        else
        {
            gpa = 0.00;
            grade = "F";
        }
    }
    // The Output of Program (Student Grade And Gpa).

    cout << "Your Grade is : " << grade << endl;
    cout << "Your GPA is : " << gpa << endl;
    return 0;
}
