# StudentToolKit — Condensed Documentation

A compact, clear README for the StudentToolKit project. This document covers the four tools included, the class structure and inheritance model, file layout, OOP concepts used, and quick start instructions for compiling and running (C++ frontend + Python PDF backend).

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
 ┌──────▼─────┐┌───▼────────┐┌───▼────────┐┌─────────▼─────┐
 │TimetableMgr││GPA/SGPACalc││PomodoroTimer││PDFMerger(Python)│
 └──────▲─────┘└───▲────────┘└───▲────────┘└─────────▲─────┘
        │           │             │                   │
   ┌────┴───┐       │             │             ┌─────┴───────┐
   │Timetable│       │             │             │PDF (Helper) │
   └────▲────┘                     │             └─────────────┘
        │
   ┌────┴───┐
   │  Slot  │
   └────────┘
```

## File structure (project workspace)

Top-level layout (present in repository):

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

This README is placed at the repository root.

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

If you'd like, I can also:

- Generate a short UML-like diagram file (ASCII or PlantUML).
- Add a small CONTRIBUTING.md or developer checklist.

---

Generated: Condensed README for StudentToolKit
