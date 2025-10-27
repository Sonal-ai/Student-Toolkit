#include "Timetable.h"
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <cstdio>
using namespace std;

int Timetable::instance_count = 0;

Timetable::Timetable() {
    ++instance_count;
}

void Timetable::clear() {
    slots.clear();
    nextId = 1;
}

int Timetable::addSlot(const Slot &s) {
    for (auto &ex : slots)
        if (s.conflictsWith(ex))
            throw runtime_error("Slot conflict with " + ex.title);

    Slot copy = s;
    copy.id = nextId++;
    slots.push_back(copy);
    return copy.id;
}

void Timetable::editSlot(int id, const Slot &updated) {
    int idx = -1;
    for (size_t i = 0; i < slots.size(); ++i)
        if (slots[i].id == id) idx = (int)i;

    if (idx == -1) throw runtime_error("Slot not found");

    for (auto &ex : slots)
        if (ex.id != id && updated.conflictsWith(ex))
            throw runtime_error("New slot conflicts with " + ex.title);

    slots[idx] = updated;
    slots[idx].id = id;
}

void Timetable::removeSlot(int id) {
    auto it = remove_if(slots.begin(), slots.end(),
        [&](const Slot &s) { return s.id == id; });
    if (it == slots.end()) throw runtime_error("Slot id not found");
    slots.erase(it, slots.end());
}

vector<Slot> Timetable::getSlotsForDay(int day) const {
    vector<Slot> out;
    for (auto &s : slots)
        if (s.day == day) out.push_back(s);
    sort(out.begin(), out.end(),
        [](auto &a, auto &b){ return a.start_min < b.start_min; });
    return out;
}

vector<Slot> Timetable::getAllSlotsWeek() const {
    vector<Slot> out = slots;
    sort(out.begin(), out.end(),
        [](auto &a, auto &b){
            if (a.day != b.day) return a.day < b.day;
            return a.start_min < b.start_min;
        });
    return out;
}

void Timetable::saveToFile(const string &path) const {
    ofstream ofs(path);
    if (!ofs) throw runtime_error("Cannot open file for writing");
    for (auto &s : slots) ofs << s.toLine() << "\n";
}

void Timetable::loadFromFile(const string &path) {
    ifstream ifs(path);
    if (!ifs) throw runtime_error("Cannot open file for reading");
    string line;
    slots.clear();
    while (getline(ifs, line)) {
        if (line.empty()) continue;
        slots.push_back(Slot::fromLine(line));
    }
}

void Timetable::deleteFile(const string &path) {
    if (remove(path.c_str()) != 0)
        throw runtime_error("Failed to delete file");
}

bool Timetable::empty() const { return slots.empty(); }
