## Quick overview

StudentToolKit is a lightweight productivity suite implemented in modern C++ (header/implementation split) with a small Python backend used only for PDF merging. Tools are exposed via a simple console UI (`main.cpp`).

Included tools (menu options):

1. 🕒 Timetable Manager
2. 🎓 GPA / SGPA Calculator
3. ⏰ Pomodoro Timer
4. 📄 PDF Merger (Python backend)
5. 🤖 Campus Support Chatbot (file-backed C++ bot)

All tools implement the `Tool` interface so they can be used polymorphically from `main.cpp`.

## High-level architecture

At runtime `main.cpp` constructs a concrete `Tool` (based on the user's choice) and calls `run()`; persistence helpers (`saveToFile`/`loadFromFile`) are provided on tools that need them.

Text-form architecture diagram:

```
                   ┌───────────────────────┐
                   │        Tool           │
                   │ (Abstract Base Class) │
                   └───────────┬───────────┘
                               │
     ┌──────────┬──────────────┼──────────────┬──────────────┬──────────────┐
     │          │              │              │              │              │
┌────▼─────┐┌───▼──────────┐┌───▼──────────┐┌───────▼──────┐┌──────────────▼──────────────┐
│Timetable ││GpaCalculator ││PomodoroTimer ││ PDFMerger     ││  ChatbotTool (C++ Bot UI)   │
│Manager   ││              ││              ││ (Python link) ││  (Campus Support System)    │
└────▲─────┘└──────▲───────┘└────────▲─────┘└───────────▲───┘└──────────────▲──────────────┘
┌────┴────┐  ┌─────┴─────┐     ┌─────┴─────┐       ┌────┴───────┐           │
│Timetable│  │ Grade Data│     │ TimerLoop │       │ PDF Helper │           │
│         │  │ & Logic   │     │  Helpers  │       │  (IO)      │    ┌──────┴────────────────────┐
└────▲────┘  └───────────┘     └───────────┘       └────────────┘    │ CampusSupportSystem (Bot) │
     │                                                               │ ┌────────────────────────┐│
  ┌──┴───┐                                                           │ │ ReportingBot           ││
  │ Slot │                                                           │ │  └─ StudentServicesBot ││
  └──────┘                                                           │ │      └─ Chatbot Base   ││
                                                                     │ └────────────────────────┘│
                                                                     │   (inherits hierarchy)    │
                                                                     │  uses StudentKnowledge*   │
                                                                     │  ├─ FAQResponse           │
                                                                     │  └─ IncidentReport        │
                                                                     └───────────────────────────┘
   

```

## Full file structure & file-by-file overview

Top-level
- `.git/` — git metadata
- `.vscode/` — VS Code settings (workspace)
- `backend/` — Python backend for PDF merging
- `include/` — public headers (tool interfaces and models)
- `src/` — C++ implementation files
- `README.md` — this file
- `StudentToolKit.exe` — compiled binary (build artifact)
- `uni-student-data.txt` — chatbot persistent data file (created/updated by the bot)

backend/
- `pdf_merge_backend.py` — Python script using `pypdf` to merge PDFs. 

include/ (headers)
- `Tool.h` — abstract base class `Tool` (interface): declares `run()`, `saveToFile()`, `loadFromFile()`, `deleteFile()`.
- `Timetable.h` — `Timetable` class: manages `Slot` entries and exposes save/load functionality.
- `TimetableManager.h` — CLI controller (`TimetableManager : Tool`) for interactive timetable operations.
- `Slot.h` — `Slot` model (id, title, day, start/end minutes, location) and serialization helpers.
- `GpaCalculator.h` — `GpaCalculator : Tool` (SGPA/CGPA logic).
- `PDFMerger.h` — `PDF` helper + `PDFMerger : Tool` (collects input and calls Python backend).
- `PomodoroTimer.h` — `PomodoroTimer : Tool` (timer loop, countdown display).
- `ChatbotCore.h` — core chatbot classes, exceptions, `StudentKnowledge` hierarchy, `Chatbot` base and derived bots (`StudentServicesBot`, `ReportingBot`, `CampusSupportSystem`).
- `ChatbotTool.h` — `ChatbotTool : Tool` wrapper that constructs a `CampusSupportSystem` (default name `UniAssist-Bot`, data file `uni-student-data.txt`) and exposes `run()`.
- `Exceptions.h` — small runtime exception types used by Timetable and others.

src/ (implementations)
- `main.cpp` — entry point and interactive menu (constructs and runs chosen `Tool`).
- `Timetable.cpp` — implementation of timetable operations and file persistence.
- `TimetableManager.cpp` — interactive UI for timetable management.
- `Slot.cpp` — `Slot` serialization and conflict detection.
- `GpaCalculator.cpp` — SGPA/CGPA calculation implementation.
- `PDFMerger.cpp` — builds the CLI invocation for `pdf_merge_backend.py` and runs it.
- `PomodoroTimer.cpp` — countdown and session handling.
- `ChatbotCore.cpp` — chatbot behavior: loading/saving responses, classify/prioritize queries, response dispatch.
- `ChatbotTool.cpp` — `ChatbotTool::run()` wiring to connect the bot to the interactive UI.

## Class summaries & responsibilities

Tool (interface)
- Declares `virtual void run()` and file helper methods. All tools inherit this to provide a uniform entry point.

Slot
- Small value-type representing a scheduled class. Provides `conflictsWith()` and serialization (`toLine()`/`fromLine()`).

Timetable
- Aggregates `Slot` instances, supports add/edit/remove, queries by day/week, and file persistence.

TimetableManager : Tool
- Interactive controller owning a `Timetable` instance. Implements interactive flows (add/edit/remove/view) and persists schedules.

GpaCalculator : Tool
- Reads subject/grade/credit input, converts grade strings to points and computes SGPA/CGPA.

PomodoroTimer : Tool
- Runs timed work/break cycles and tracks sessions. Contains countdown helpers.

PDF & PDFMerger : Tool
- `PDF` holds a file path and textual page ranges (e.g. `1-3`). `PDFMerger` gathers user selections and calls the Python backend to perform the actual I/O.

Chatbot (CampusSupportSystem) — brief
- The bot stores `StudentKnowledge` entries (FAQResponse or IncidentReport) in a move-only `ResponseContainer`. It supports learning new entries and persists them to `uni-student-data.txt`.

## Campus Support Chatbot (detailed)

The chatbot is a lightweight, file-backed conversational assistant implemented in C++ and available from the main menu as option 5. It's intended to be an example of applying OOP to a small knowledge base and to provide useful campus-support responses.

Key concepts & classes
- `StudentKnowledge` (abstract): base for knowledge entries. Provides `displayResponse()` and `save()`.
- `FAQResponse`: simple keyword→answer mapping.
- `IncidentReport`: templates for higher-severity issues with an associated `Severity`.
- `ResponseContainer<string, unique_ptr<StudentKnowledge>>`: move-only container pairing a keyword with its knowledge entry.
- `Chatbot`: base bot that manages a vector of `ResponseContainer`s, loads/saves data, and provides `respond()` and `promptForLearning()`.
- `StudentServicesBot`, `ReportingBot`, `CampusSupportSystem`: derived layers adding specialized greetings, services list, and incident prioritization.

Persistence & usage
- Default data file: `uni-student-data.txt` (created/updated by the bot). Keep this file writable for persistence.
- Typical user flow: run option 5 → ask a query → known keywords are answered → unknown queries can be taught and persisted.

Errors & robustness
- Chatbot-specific exceptions: `ChatbotException`, `MemoryFullException`, `FileIOException`.

Security note
- The bot stores plain text responses — avoid storing sensitive data there.

## OOP concepts showcased

1. Encapsulation — private data in `Slot`, `PDF`, `Timetable`.
2. Abstraction — `Tool` interface hides implementation details.
3. Inheritance — `TimetableManager`, `GpaCalculator`, `PomodoroTimer`, `PDFMerger`, `ChatbotTool` derive from `Tool`.
4. Polymorphism — runtime dispatch of `run()` using base `Tool` pointers.
5. Composition/Aggregation — `Timetable` contains `Slot`s; `TimetableManager` contains a `Timetable`.
6. Operator overloading — `PDF::operator+()` as a logical helper.
7. Static members — counters (e.g., `Timetable::instance_count`, Pomodoro session counters).
8. Exception handling — `Exceptions.h` and chatbot exceptions.
9. File I/O — persistence for timetables and chatbot data.
10. Templates & RAII — `ResponseContainer` demonstrates move semantics and ownership.

## Build & run (Windows PowerShell)

Requirements
- C++17 (g++ or MSVC)
- Python 3.8+ and `pypdf` for PDF merging

Build (PowerShell, using g++)

```powershell
g++ -std=c++17 -Iinclude src\*.cpp -o StudentToolKit.exe
```

Run

```powershell
.\StudentToolKit.exe
```

PDF merging notes
- Ensure Python is on PATH and install `pypdf`:

```powershell
python -m pip install --user pypdf
```

Example PDF merge (from project root):

```powershell
python backend\pdf_merge_backend.py merged.pdf notes.pdf|1-3 assignment.pdf|all
```

## Example usage flows (short)

- Timetable Manager: add a `Slot`, view day/week, save to `mytimetable.txt`.
- GPA Calculator: input subjects and credits, get SGPA.
- Pomodoro Timer: start a 25/5 session loop.
- PDF Merger: choose files and ranges, produce `merged.pdf`.
- Chatbot: run option 5, ask campus questions, teach the bot new FAQs.

## Developer notes

- Headers live in `include/`, implementations in `src/`.
- To add a new tool: derive from `Tool`, implement `run()` and add menu wiring in `main.cpp`.
- Keep `uni-student-data.txt` backed up if you rely on chatbot persistence.


## Summary

This README provides a concise description of the StudentToolKit project, its class design, file layout, and instructions to build and run. The implementation demonstrates core OOP principles and a practical hybrid C++/Python integration for PDF merging.


