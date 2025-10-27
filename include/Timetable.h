#ifndef TIMETABLE_H
#define TIMETABLE_H
#include "Slot.h"
#include <vector>
#include <string>
using namespace std;

class Timetable {
public:
    static int instance_count; // static variable to count objects

private:
    vector<Slot> slots;
    int nextId = 1;

public:
    Timetable();
    void clear();
    int addSlot(const Slot &s);
    void editSlot(int id, const Slot &updated);
    void removeSlot(int id);
    vector<Slot> getSlotsForDay(int day) const;
    vector<Slot> getAllSlotsWeek() const;

    void saveToFile(const string &path) const;
    void loadFromFile(const string &path);
    void deleteFile(const string &path);

    bool empty() const;
};

#endif
