#ifndef POMODORO_TIMER_H
#define POMODORO_TIMER_H

#include "Tool.h"
#include <string>
using namespace std;

class PomodoroTimer : public Tool {
private:
    int workDuration;      // in minutes
    int breakDuration;     // in minutes
    int completedSessions; // total completed cycles

    void startSession(int workMin, int breakMin);
    void countdown(int seconds, const string &label);

public:
    PomodoroTimer();
    void run() override;

    // File methods (not used for this tool)
    void saveToFile(const string&) override {}
    void loadFromFile(const string&) override {}
    void deleteFile(const string&) override {}
};

#endif
