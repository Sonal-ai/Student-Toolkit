#include <iostream>
#include "TimetableManager.h"
#include "GPACalculator.h"
#include "PomodoroTimer.h"
#include "PDFMerger.h"
using namespace std;

int main() {
    cout << "=== Student ToolKit ===\n";
    cout << "1. Timetable Manager\n";
    cout << "2. GPA Calculator\n";
    cout << "3. Pomodoro Timer\n";
    cout << "4. PDF Merger\n";
    cout << "5. Exit\n";

    int choice;
    cout << "Select: ";
    cin >> choice;
    cin.ignore(); // flush newline

    if (choice == 1) {
        TimetableManager manager;
        manager.run();
    }
    else if (choice == 2) {
        GpaCalculator gpaCalc;
        gpaCalc.run();
    } 
    else if (choice == 3) {
        PomodoroTimer pomodoro;
        pomodoro.run();
    }
    else if (choice == 4) {
        PDFMerger pdfMerger;
        pdfMerger.run();
    }
    else if (choice == 5) {
        cout << "Exiting...\n";
    } 
    else {
        cout << "Invalid choice. Exiting...\n";
    }

    cout << "Goodbye!\n";
    return 0;
}
