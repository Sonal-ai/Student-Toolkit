#include "Tool.h"
#include "TimetableManager.h"
#include "GpaCalculator.h"
#include "PomodoroTimer.h"
#include "PDFMerger.h"
#include "ChatbotTool.h"

#include <iostream>
#include <memory>
using namespace std;

int main() {
    while (true) {
        cout << "\n=====================================================\n";
        cout << "               STUDENT TOOLKIT - MAIN MENU           \n";
        cout << "=====================================================\n";
        cout << " [1]  Timetable Manager\n";
        cout << " [2]  GPA / SGPA Calculator\n";
        cout << " [3]  Pomodoro Timer\n";
        cout << " [4]  PDF Merger\n";
        cout << " [5]  Campus Support Chatbot\n";
        cout << "-----------------------------------------------------\n";
        cout << " [0]  Exit\n";
        cout << "=====================================================\n";
        cout << " Enter your choice: ";

        int choice;
        cin >> choice;
        cin.ignore();

        unique_ptr<Tool> tool;

        switch (choice) {
        case 1: tool = make_unique<TimetableManager>(); break;
        case 2: tool = make_unique<GpaCalculator>(); break;
        case 3: tool = make_unique<PomodoroTimer>(); break;
        case 4: tool = make_unique<PDFMerger>(); break;
        case 5: tool = make_unique<ChatbotTool>(); break;
        case 0:
            cout << "Goodbye!\n";
            return 0;
        default:
            cout << "Invalid option.\n";
            continue;
        }

        cout << "\n-----------------------------------------------------\n";
        tool->run();
        cout << "-----------------------------------------------------\n";
    }
}
