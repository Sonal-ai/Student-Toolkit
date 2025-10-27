#include "Slot.h"
#include <sstream>
#include <vector>
#include <stdexcept>
#include <algorithm>
using namespace std;

Slot::Slot() = default;

Slot::Slot(int id, string title, int day, int start, int end, string loc)
    : id(id), title(move(title)), day(day),
      start_min(start), end_min(end), location(move(loc)) {}

bool Slot::conflictsWith(const Slot &other) const {
    if (day != other.day) return false;
    return (start_min < other.end_min) && (other.start_min < end_min);
}

string Slot::toLine() const {
    ostringstream oss;
    oss << id << "|" << title << "|" << day << "|" << start_min << "|" << end_min << "|" << location;
    return oss.str();
}

Slot Slot::fromLine(const string &line) {
    stringstream ss(line);
    string part;
    vector<string> parts;
    while (getline(ss, part, '|')) parts.push_back(part);
    if (parts.size() != 6) throw runtime_error("Invalid slot line format");
    Slot s;
    s.id = stoi(parts[0]);
    s.title = parts[1];
    s.day = stoi(parts[2]);
    s.start_min = stoi(parts[3]);
    s.end_min = stoi(parts[4]);
    s.location = parts[5];
    return s;
}
