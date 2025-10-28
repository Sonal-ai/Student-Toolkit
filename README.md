## Overview

StudentToolKit is a mini productivity suite targeted at students. It's implemented primarily in modern C++ (OOP-based) and integrates a small Python backend for PDF merging.

Included tools:

- 🕒 Timetable Manager
- 🎓 GPA / SGPA Calculator
- ⏰ Pomodoro Timer
- 📄 PDF Merger (Python backend)

Each tool derives from a common abstract base class `Tool` so they share a consistent interface and can be used polymorphically from the top-level application.

## High-level Architecture

At runtime the program can instantiate any tool derived from `Tool` and call `run()`; each tool implements its own interaction logic and file handling.

Conceptual diagram (text-form):

```
                   ┌───────────────────────┐
                   │        Tool           │
                   │ (Abstract Base Class) │
                   └───────────┬───────────┘
                               │
        ┌──────────┬───────────┼────────────┬──────────┐
        │          │           │            │          │
 ┌──────▼─────┐┌───▼────────┐┌───▼────────┐┌─────────▼────────┐
 │TimetableMgr││GPA/SGPACalc││PomodoroTimer││PDFMerger(Python)│
 └──────▲─────┘└───▲────────┘└───▲────────┘└─────────▲────────┘
        │                                             │
   ┌────┴───┐                                   ┌─────┴───────┐
   │Timetable│                                  │PDF (Helper) │
   └────▲────┘                                  └─────────────┘
        │
   ┌────┴───┐
   │  Slot  │
   └────────┘
```

## File structure (project workspace)

Top-level layout (present in repository):
```
- `backend/`
  - `pdf_merge_backend.py`  — Python script using `pypdf` to merge PDFs
- `include/`
  - `Exceptions.h`
  - `GpaCalculator.h`
  - `PDFMerger.h`
  - `PomodoroTimer.h`
  - `Slot.h`
  - `Timetable.h`
  - `TimetableManager.h`
  - `Tool.h`
- `src/`
  - `GpaCalculator.cpp`
  - `main.cpp`
  - `PDFMerger.cpp`
  - `PomodoroTimer.cpp`
  - `Slot.cpp`
  - `Timetable.cpp`
  - `TimetableManager.cpp`
```
## Classes & Responsibilities (concise)

Below are the primary classes, their responsibilities and how they relate by inheritance and composition.

- `Tool` (abstract base class)
  - Purpose: common interface for all tools. Declares virtual methods such as `run()`, `saveToFile()`, `loadFromFile()`, and `deleteFile()`.
  - OOP: abstraction (interface), polymorphism (derived classes override `run()`).

- `Slot`
  - Represents a single timetable entry (subject, day, time, location).
  - Encapsulates its data and provides methods to display/edit.
  - Used by `Timetable` (composition / aggregation).

- `Timetable`
  - Holds a collection (e.g., `std::vector<Slot>`) and methods to add, edit, remove, save and load slots.
  - Responsible for week/day views and basic validation.

- `TimetableManager : public Tool`
  - Controller that owns a `Timetable` instance and exposes user interaction via `run()`.
  - Implements `Tool`'s virtual methods for persistence.

- `GPACalculator : public Tool`
  - Calculates SGPA/CGPA from subject grades and credits.
  - Encapsulates grade-to-point mapping and exposes `calculateSGPA()` / `calculateCGPA()`.

- `PomodoroTimer : public Tool`
  - Provides focus/break timer logic. Uses `sleep`/countdown loops internally.
  - Contains configurable durations; may use static members for session counters.

- `PDF` (helper class)
  - Represents a single PDF path and optional page ranges to select.
  - Encapsulates path and ranges; overloads `operator+` for logical combination.

- `PDFMerger : public Tool`
  - Collects inputs and invokes the Python backend to perform actual PDF merging.
  - Example integration: spawn `python backend/pdf_merge_backend.py output.pdf file1.pdf|1-3 file2.pdf|all`

Relationship summary:

- Inheritance: all concrete tool classes derive from `Tool`.
- Composition: `TimetableManager` contains a `Timetable`; `Timetable` contains `Slot` objects; `PDFMerger` uses `PDF` helper objects and the Python backend.

## OOP concepts used (short list)

1. Classes & Objects — `Slot`, `Timetable`, `Tool`, `PDF`, etc.
2. Encapsulation — private data members, public accessors/mutators.
3. Abstraction — `Tool` defines the tool contract.
4. Inheritance — concrete tools derive from `Tool`.
5. Polymorphism — runtime dispatch of `run()`.
6. Function overloading — calculator methods (e.g., SGPA/CGPA).
7. Operator overloading — `PDF::operator+()` to combine logical PDFs.
8. Static members — counters like session count for Pomodoro.
9. Exception handling — input validation and file errors.
10. File handling — save/load timetables and PDF merging.

## Python backend (PDF merging)

- Path: `backend/pdf_merge_backend.py`
- Uses: `pypdf` (install with `pip install pypdf`)
- Behavior: It accepts an output filename followed by one or more input specs where each input is `path|ranges` (e.g. `notes.pdf|1-3,5` or `doc.pdf|all`). The script loads pages accordingly and writes the merged PDF.

Example (concept):

```
python backend/pdf_merge_backend.py merged.pdf Notes.pdf|1-3 Assignment.pdf|all
```

## Quick start (Windows PowerShell)

Requirements:

- C++17-compatible compiler (e.g., g++ or MSVC)
- Python 3.8+ and `pypdf` for the PDF backend

Compile (PowerShell example using g++):

```powershell
g++ -std=c++17 -Iinclude src\*.cpp -o StudentToolKit.exe
```

Run the program:

```powershell
.\StudentToolKit.exe
```

Choose the tool from the interactive menu (1..4). For PDF merging, ensure Python is on PATH and `pypdf` is installed.

Install Python dependency (PowerShell):

```powershell
python -m pip install --user pypdf
```

Notes on PDF merging:

- The C++ `PDFMerger` constructs a command line and calls the Python backend. The Python script performs the heavy lifting (reading/writing pages). This is a simple, robust separation of concerns: C++ handles UI and orchestration; Python handles PDF I/O.

## Tool 5 — Campus Support Chatbot (Student Services)

The project includes a lightweight, file-backed campus support chatbot implemented entirely in C++ (no external runtime dependency). It's exposed from the main menu as option [5] "Campus Support Chatbot" and is implemented with a small class hierarchy to demonstrate OOP design for conversational tools.

Key files:

- `include/ChatbotCore.h` — core chatbot classes, exceptions, and knowledge-entry types
- `include/ChatbotTool.h` — `ChatbotTool` wrapper deriving from `Tool` and wiring the bot to the UI

Design summary:

- `StudentKnowledge` (abstract) — base class for knowledge entries stored by the bot. Concrete types include `FAQResponse` and `IncidentReport`. Each entry encapsulates a keyword, response/display logic, and a severity (for incident reports).
- `ResponseContainer<T1,T2>` — thin template wrapper describing a (keyword, unique_ptr<StudentKnowledge>) pair used to store the bot's memory. It is move-only to avoid accidental copies.
- `Chatbot` (base) — owns an internal vector of responses, provides persistence (`loadResponses()` / `saveResponses()`), learning methods (`learnFAQ`, `learnIncident`), greeting/farewell, and response dispatch logic.
- `StudentServicesBot` : public Chatbot — adds convenience methods to show campus services and a customized greeting.
- `ReportingBot` : public StudentServicesBot — adds a simple incident classifier and a `prioritizeQuery()` method that maps queries to a `Severity` enum (LOW, MEDIUM, HIGH, EMERGENCY).
- `CampusSupportSystem` : public ReportingBot — final integrated bot used by the UI (`ChatbotTool`). It exposes `displayProtocols()` and overrides `greet()`.

Exceptions and robustness:

- `ChatbotException`, `MemoryFullException`, and `FileIOException` are provided in `ChatbotCore.h` to encapsulate error cases (memory capped responses, file I/O failures during load/save).

Persistence and data file:

- The bot stores learned responses in a text file (the default used in the code is `uni-student-data.txt`). The `ChatbotTool` constructor creates the `CampusSupportSystem` with that filename.

User flow (example):

1. From the main menu run option 5 (Campus Support Chatbot).
2. The bot greets the user and accepts a free-text query.
3. If the query matches a known keyword the bot responds with the corresponding `FAQResponse` or `IncidentReport` and may display severity and reporting contact.
4. If unknown, the bot can prompt the user to teach it (store FAQ or an incident template) and the bot will persist the new entry to `uni-student-data.txt`.

Build/runtime notes:

- No additional packages are required for the chatbot — it is standard C++ and uses the existing headers/sources.
- Ensure the data file `uni-student-data.txt` is writable by the running process if you want persistence across runs.

Security note:

- The chatbot persists simple text records; do not store secrets there. If you later add file paths, sanitize inputs before writing.


## Example usage flows (brief)

- Timetable Manager: add/edit/remove `Slot`s, save to a text file, load later.
- GPA Calculator: input subject, credit, and grade; compute SGPA/CGPA with validation.
- Pomodoro Timer: configure work/break durations and start sessions; session count tracked statically.
- PDF Merger: provide multiple PDF paths and optional page ranges; produce a single merged PDF.

## Small developer notes

- Keep header declarations in `include/` and implementations in `src/`.
- If you add new tools, derive them from `Tool` and override `run()` for interactive behavior.

## Summary

This README provides a concise description of the StudentToolKit project, its class design, file layout, and instructions to build and run. The implementation demonstrates core OOP principles and a practical hybrid C++/Python integration for PDF merging.


