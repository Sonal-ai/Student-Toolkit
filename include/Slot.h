#ifndef SLOT_H
#define SLOT_H
#include <string>
using namespace std;

class Slot {
public:
    int id;              // unique id
    string title;   // name of class
    int day;             // 0=Sun ... 6=Sat
    int start_min;       // start time in minutes from midnight
    int end_min;         // end time in minutes
    string location;

    Slot();
    Slot(int id, string title, int day, int start, int end, string loc);

    bool conflictsWith(const Slot &other) const;  // checks overlap
    string toLine() const;                   // save slot as line for file
    static Slot fromLine(const string &line);// load slot from line
};

#endif
