# Note-System
Console-based Note and Knowledge Management System using C++ OOP

## Run the console demo

Build from the repository root with a C++11 compiler.

```bash
g++ -std=c++11 -Iinclude main.cpp src/*.cpp -o note_system.exe
```

In Windows PowerShell, run `.\note_system.exe`. On Linux, run `./note_system.exe`.
The demo prints the Analytics report after the existing note operations.

## Member 4 · Analytics & Statistics

`note_analytics::collect(manager)` reads the current notes from `NoteManager`
and returns the word count per note and overall, plus counts by type,
category and creation date. `note_analytics::print(report, output)` writes the report
to a console or another output stream.

New notes record the local calendar date. Reloading a saved note restores its
original date. Older records with an empty or invalid date appear as
`(Unknown date)`. The report uses the word count supplied by each note class
and prints no note contents.
