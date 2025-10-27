#include "TimetableManager.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <stdexcept>
#include <algorithm>
using namespace std;

// ---------- Helper Functions ----------
static string minutesToHHMM(int mins) {
    int h = mins / 60;
    int m = mins % 60;
    ostringstream oss;
    oss << setw(2) << setfill('0') << h << ":"
        << setw(2) << setfill('0') << m;
    return oss.str();
}

static int parseTimeToMinutes(const string &hhmm) {
    int h, m;
    char colon;
    istringstream iss(hhmm);
    if (!(iss >> h >> colon >> m) || colon != ':')
        throw runtime_error("Invalid time format. Use HH:MM");
    if (h < 0 || h > 23 || m < 0 || m > 59)
        throw runtime_error("Time out of range.");
    return h * 60 + m;
}

static string trim(const string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static string dayName(int d) {
    static const char *names[] = {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
    if (d < 0 || d > 6) return "Invalid";
    return names[d];
}

// ---------- TimetableManager Methods ----------

void TimetableManager::run() {
    cout << "=== Timetable Manager ===\n";
    cout << "Commands:\n"
         << "  new        - Create new (empty) timetable\n"
         << "  add        - Add a slot\n"
         << "  edit       - Edit one slot (by id)\n"
         << "  remove     - Remove a slot (by id)\n"
         << "  viewday    - View slots for a day\n"
         << "  viewweek   - View whole week\n"
         << "  save       - Save timetable to file\n"
         << "  load       - Load timetable from file\n"
         << "  deletefile - Delete a saved file\n"
         << "  stats      - Show static info\n"
         << "  help       - Show this help\n"
         << "  exit       - Exit tool\n";

    string cmd;
    while (true) {
        cout << "\n> ";
        getline(cin, cmd);
        cmd = trim(cmd);
        if (cmd == "exit") break;
        else if (cmd == "new") {
            tt.clear();
            currentFilename.clear();
            cout << "New timetable created.\n";
        }
        else if (cmd == "add") {
            try {
                addSlotInteractive();
            } catch (const exception &e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        else if (cmd == "edit") {
            try {
                editSlotInteractive();
            } catch (const exception &e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        else if (cmd == "remove") {
            try {
                removeSlotInteractive();
            } catch (const exception &e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        else if (cmd == "viewday") {
            viewDayInteractive();
        }
        else if (cmd == "viewweek") {
            viewWeek();
        }
        else if (cmd == "save") {
            try {
                if (currentFilename.empty()) {
                    cout << "Enter filename to save: ";
                    getline(cin, currentFilename);
                    currentFilename = trim(currentFilename);
                }
                tt.saveToFile(currentFilename);
                cout << "Saved to " << currentFilename << "\n";
            } catch (const exception &e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        else if (cmd == "load") {
            try {
                cout << "Enter filename to load: ";
                string f;
                getline(cin, f);
                f = trim(f);
                tt.loadFromFile(f);
                currentFilename = f;
                cout << "Loaded from " << f << "\n";
            } catch (const exception &e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        else if (cmd == "deletefile") {
            cout << "Enter filename to delete: ";
            string f;
            getline(cin, f);
            f = trim(f);
            try {
                tt.deleteFile(f);
                cout << "Deleted " << f << "\n";
            } catch (const exception &e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
        else if (cmd == "stats") {
            cout << "Timetable instances created: " << Timetable::instance_count << "\n";
            cout << "Empty? " << (tt.empty() ? "Yes" : "No") << "\n";
        }
        else if (cmd == "help") {
            cmdShowHelp();
        }
        else {
            cout << "Unknown command. Try again.\n";
        }
    }

    cout << "Exiting Timetable Manager...\n";
}

// ---------- Helper Interactive Commands ----------

void TimetableManager::addSlotInteractive() {
    string title, st, en, loc;
    int day;

    cout << "Title: ";
    getline(cin, title);
    title = trim(title);

    cout << "Day (0=Sun 1=Mon ... 6=Sat): ";
    cin >> day;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Start time (HH:MM): ";
    getline(cin, st);
    cout << "End time (HH:MM): ";
    getline(cin, en);
    cout << "Location: ";
    getline(cin, loc);

    int start = parseTimeToMinutes(trim(st));
    int end = parseTimeToMinutes(trim(en));
    if (end <= start) throw runtime_error("End must be after start.");

    Slot s(0, title, day, start, end, loc);
    int id = tt.addSlot(s);
    cout << "Added slot id " << id << "\n";
}

void TimetableManager::editSlotInteractive() {
    cout << "Enter slot ID to edit: ";
    int id;
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Slot> all = tt.getAllSlotsWeek();
    Slot found;
    bool ok = false;
    for (auto &s : all) if (s.id == id) { found = s; ok = true; break; }
    if (!ok) throw runtime_error("Slot not found.");

    cout << "Editing slot [" << id << "] " << found.title << " (" << dayName(found.day) << " "
         << minutesToHHMM(found.start_min) << "-" << minutesToHHMM(found.end_min) << ")\n";

    string title, st, en, loc;
    int day = found.day;
    cout << "New title (blank = keep): ";
    getline(cin, title);
    if (trim(title).empty()) title = found.title;

    cout << "New day (0-6, blank = keep): ";
    string d;
    getline(cin, d);
    if (!trim(d).empty()) day = stoi(trim(d));

    cout << "New start (HH:MM, blank = keep): ";
    getline(cin, st);
    int start = found.start_min;
    if (!trim(st).empty()) start = parseTimeToMinutes(trim(st));

    cout << "New end (HH:MM, blank = keep): ";
    getline(cin, en);
    int end = found.end_min;
    if (!trim(en).empty()) end = parseTimeToMinutes(trim(en));

    cout << "New location (blank = keep): ";
    getline(cin, loc);
    if (trim(loc).empty()) loc = found.location;

    Slot updated(0, title, day, start, end, loc);
    tt.editSlot(id, updated);
    cout << "Slot updated.\n";
}

void TimetableManager::removeSlotInteractive() {
    cout << "Enter slot id to remove: ";
    int id;
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    tt.removeSlot(id);
    cout << "Slot removed.\n";
}

void TimetableManager::viewDayInteractive() {
    cout << "Enter day (0=Sun ... 6=Sat): ";
    int d;
    cin >> d;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    auto slots = tt.getSlotsForDay(d);
    if (slots.empty()) {
        cout << "No slots on " << dayName(d) << "\n";
        return;
    }
    cout << "--- " << dayName(d) << " ---\n";
    for (auto &s : slots) {
        cout << "[" << s.id << "] " << minutesToHHMM(s.start_min)
             << "-" << minutesToHHMM(s.end_min)
             << " | " << s.title << " @ " << s.location << "\n";
    }
}

void TimetableManager::viewWeek() {
    auto slots = tt.getAllSlotsWeek();
    if (slots.empty()) {
        cout << "(Timetable empty)\n";
        return;
    }
    int currentDay = -1;
    for (auto &s : slots) {
        if (s.day != currentDay) {
            currentDay = s.day;
            cout << "\n" << dayName(currentDay) << ":\n";
        }
        cout << "[" << s.id << "] " << minutesToHHMM(s.start_min)
             << "-" << minutesToHHMM(s.end_min)
             << " | " << s.title << " @ " << s.location << "\n";
    }
}

void TimetableManager::cmdShowHelp() {
        cout << R"(
Commands:
  new        - Create new (empty) timetable
  add        - Add a slot
  edit       - Edit one slot (by id)
  remove     - Remove a slot (by id)
  viewday    - View slots for a day
  viewweek   - View whole week
  save       - Save timetable to file
  load       - Load timetable from file
  deletefile - Delete a saved file
  stats      - Show some internal stats (demonstrates static member)
  help       - Show this help
  exit       - Exit tool
)";
    }

    
// ---------- Inherited methods from Tool ----------
void TimetableManager::saveToFile(const string &path) { tt.saveToFile(path); }
void TimetableManager::loadFromFile(const string &path) { tt.loadFromFile(path); }
void TimetableManager::deleteFile(const string &path) { tt.deleteFile(path); }
