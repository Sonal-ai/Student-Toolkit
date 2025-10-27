#include "GpaCalculator.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <algorithm>
#include <limits>

using namespace std;

// ------------------ Grade to Point Conversion ------------------
int GpaCalculator::gradeToPoint(const string &grade) {
    static map<string, int> gradeMap = {
        {"O",10},{"A+",9},{"A",8},{"B+",7},
        {"B",6},{"C",5},{"P",4},{"F",0}
    };
    auto g = gradeMap.find(grade);
    if (g != gradeMap.end()) return g->second;
    throw invalid_argument("Invalid grade entered. Use O, A+, A, B+, B, C, P, or F.");
}

// ------------------ SGPA Calculation ------------------
void GpaCalculator::calcSGPA() {
    int n;
    cout << "\nEnter number of subjects: ";
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (n <= 0) {
        cout << "Invalid number of subjects.\n";
        return;
    }

    double totalPoints = 0;
    double totalCredits = 0;

    for (int i = 0; i < n; ++i) {
        string name, grade;
        int credits;

        cout << "\nSubject " << (i + 1) << " name: ";
        getline(cin, name);

        cout << "Credits: ";
        cin >> credits;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Grade (O/A+/A/B+/B/C/P/F): ";
        getline(cin, grade);
        grade.erase(remove_if(grade.begin(), grade.end(), ::isspace), grade.end());
        transform(grade.begin(), grade.end(), grade.begin(), ::toupper);

        try {
            int point = gradeToPoint(grade);
            totalPoints += credits * point;
            totalCredits += credits;
        } catch (const exception &e) {
            cout << "Error: " << e.what() << "\n";
            --i; // repeat this subject
        }
    }

    if (totalCredits == 0) {
        cout << "No valid credits entered.\n";
        return;
    }

    double sgpa = totalPoints / totalCredits;
    cout << fixed << setprecision(2);
    cout << "\nYour SGPA = " << sgpa << " / 10.00\n";
}

// ------------------ CGPA Calculation ------------------
void GpaCalculator::calcCGPA() {
    int n;
    cout << "\nEnter number of semesters: ";
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (n <= 0) {
        cout << "Invalid number of semesters.\n";
        return;
    }

    double totalWeighted = 0;
    double totalCredits = 0;

    for (int i = 0; i < n; ++i) {
        double sgpa;
        double credits;

        cout << "\nSemester " << (i + 1) << " SGPA: ";
        cin >> sgpa;

        cout << "Total credits for semester " << (i + 1) << ": ";
        cin >> credits;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (sgpa < 0 || sgpa > 10) {
            cout << "SGPA must be between 0 and 10.\n";
            --i;
            continue;
        }

        totalWeighted += sgpa * credits;
        totalCredits += credits;
    }

    if (totalCredits == 0) {
        cout << "Total credits cannot be zero.\n";
        return;
    }

    double cgpa = totalWeighted / totalCredits;
    cout << fixed << setprecision(2);
    cout << "\nYour CGPA = " << cgpa << " / 10.00\n";
}

// ------------------ Main run() loop ------------------
void GpaCalculator::run() {
    while (true) {
        cout << "\n=== GPA Calculator ===\n";
        cout << "1. Calculate SGPA\n";
        cout << "2. Calculate CGPA\n";
        cout << "3. Exit\n";
        cout << "Select option: ";

        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) calcSGPA();
        else if (choice == 2) calcCGPA();
        else if (choice == 3) break;
        else cout << "Invalid choice.\n";
    }

    cout << "Exiting GPA Calculator...\n";
}
