#include "PomodoroTimer.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <limits>

using namespace std;

PomodoroTimer::PomodoroTimer() {
    workDuration = 25;      // default 25 minutes
    breakDuration = 5;      // default 5 minutes
    completedSessions = 0;
}

void PomodoroTimer::countdown(int seconds, const string &label) {
    const char spinner[] = {'|', '/', '-', '\\'};
    int spinIndex = 0;
    int totalTicks = seconds * 10; // updates every 0.1 second

    auto start = chrono::steady_clock::now();
    for (int tick = 0; tick <= totalTicks; ++tick) {
        auto now = chrono::steady_clock::now();
        int elapsed = chrono::duration_cast<chrono::seconds>(now - start).count();
        int remaining = seconds - elapsed;

        if (remaining < 0) remaining = 0;

        int mins = remaining / 60;
        int secs = remaining % 60;

        cout << "\r[" << label << "] "
             << setw(2) << setfill('0') << mins << ":"
             << setw(2) << setfill('0') << secs << " remaining  "
             << spinner[spinIndex++ % 4] <<"\t\t" << flush;

        this_thread::sleep_for(chrono::milliseconds(100));
    }
    cout << "\n";
}

void PomodoroTimer::startSession(int workMin, int breakMin) {
    cout << "\nPomodoro started! Focus for " << workMin << " minutes.\n";
    countdown(workMin * 60, "Work");

    cout << "\nWork session complete! Time for a " << breakMin << " minute break.\n";
    countdown(breakMin * 60, "Break");

    completedSessions++;
    cout << "\n Session completed! Total completed sessions: " << completedSessions << "\n";
}

void PomodoroTimer::run() {
    while (true) {
        cout << "\n=== Pomodoro Timer ===\n";
        cout << "1. Start Pomodoro (25 min work / 5 min break)\n";
        cout << "2. Custom Pomodoro durations\n";
        cout << "3. View Stats\n";
        cout << "4. Exit\n";
        cout << "Select: ";

        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            startSession(workDuration, breakDuration);
        }
        else if (choice == 2) {
            cout << "Enter work duration (minutes): ";
            int w;
            cin >> w;
            cout << "Enter break duration (minutes): ";
            int b;
            cin >> b;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (w <= 0 || b <= 0) {
                cout << "Durations must be positive numbers.\n";
                continue;
            }

            startSession(w, b);
        }
        else if (choice == 3) {
            cout << "Total completed Pomodoro sessions: " << completedSessions << "\n";
        }
        else if (choice == 4) {
            cout << "Exiting Pomodoro Timer...\n";
            break;
        }
        else {
            cout << "Invalid choice. Please try again.\n";
        }
    }
}
