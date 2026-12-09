#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Enter number of courses: ";
    cin >> n;

    if (n <= 0) {
        cout << "Courses must be more than 0.\n";
        return 1;
    }

    vector<string> names(n);
    vector<double> grades(n), credits(n);
    double totalPoints = 0, totalCredits = 0;

    for (int i = 0; i < n; i++) {
        cout << "\nCourse " << i + 1 << " name: ";
        cin >> names[i];
        cout << "Grade points (0 to 4): ";
        cin >> grades[i];
        cout << "Credit hours: ";
        cin >> credits[i];

        if (grades[i] < 0 || grades[i] > 4 || credits[i] <= 0) {
            cout << "Invalid input. Run again.\n";
            return 1;
        }

        totalPoints += grades[i] * credits[i];
        totalCredits += credits[i];
    }

    double gpa = totalPoints / totalCredits;

    cout << fixed << setprecision(2);
    cout << "\n----- Result -----\n";
    for (int i = 0; i < n; i++) {
        cout << names[i] << " | Grade: " << grades[i]
             << " | Credits: " << credits[i] << endl;
    }
    cout << "Total Credits: " << totalCredits << endl;
    cout << "Semester GPA: " << gpa << endl;

    char choice;
    cout << "\nDo you have previous semesters? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        double prevCredits, prevCgpa;
        cout << "Previous total credits: ";
        cin >> prevCredits;
        cout << "Previous CGPA: ";
        cin >> prevCgpa;

        double cgpa = (prevCgpa * prevCredits + totalPoints)
                      / (prevCredits + totalCredits);
        cout << "Overall CGPA: " << cgpa << endl;
    } else {
        cout << "Overall CGPA: " << gpa << endl;
    }

    return 0;
}
