#ifndef TIMETABLE_MANAGER_H
#define TIMETABLE_MANAGER_H
#include "Tool.h"
#include "Timetable.h"
using namespace std;

class TimetableManager : public Tool {
private:
    Timetable tt;
    string currentFilename;
    void addSlotInteractive();
    void editSlotInteractive();
    void removeSlotInteractive();
    void viewDayInteractive();
    void viewWeek();
    void cmdShowHelp();

public:
    void run() override;
    void saveToFile(const string &path) override;
    void loadFromFile(const string &path) override;
    void deleteFile(const string &path) override;
};
#endif
