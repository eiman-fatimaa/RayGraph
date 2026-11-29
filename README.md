# Beam Routing Path Validation System (DSA Assignment 2)
Optical table layout checker: traces a laser and beam splitters on a grid using our own queue and our own AVL tree, then prints a PASS or FAIL report.

Links
- Report (Google Doc): https://docs.google.com/document/d/1Uy81y7kw2P4flDu9pxX8mBgFHMY5rAqHUPthUXyPNus/edit?tab=t.0
- Drive folder (slides and final files): https://drive.google.com/drive/u/0/folders/1H4VhpUqpcS6XUgssUJQ7fsT5hLmE7Xla
- Code: https://github.com/eiman-fatimaa/Beam-Routing-Path-Validation-System

## Compile
    g++ -std=c++11 -Wall -o beam main.cpp

Everything is in header files included by main.cpp, so this one command builds the whole program. Do not add separate .cpp files.

## Run
    ./beam tests/some_grid.txt          (Windows PowerShell: .\beam.exe tests\some_grid.txt)
    ./beam tests/some_grid.txt --compare   also runs the boolean-array baseline

If no file is given, the grid is read from standard input.

## Grid legend
| Character | Meaning |
|---|---|
| `.` | empty cell |
| `W` | wall (a beam stops before entering) |
| `/` and `\` | mirrors |
| `B` | beam splitter |
| `D` | detector |
| `X` | keep-out cell (must not be reached) |
| `>` `<` `^` `v` | the laser and its direction (exactly one) |

Input rules: a rectangle, at most 50 by 50, one laser, allowed characters only. Anything else is rejected with an error message.

## Output
Detectors lit out of total, unlit detectors, keep-out cells reached, cells lit, revisits, and the verdict. PASS means every detector is lit and no keep-out cell is reached. Zero detectors counts as PASS if no keep-out cell is reached.

## Files and owners
| File | Owner | Purpose |
|---|---|---|
| main.cpp | P1 | reads the grid, traces, prints the report |
| grid.h | P1 | grid storage, loading, validation |
| report.h | P1 | report and PASS/FAIL verdict |
| README.md | P1 | links, compile and run instructions |
| queue.h | P4 | own linked-list queue |
| baseline.h | P4 | boolean-array version for the comparison |
| tests/ | P4 (invalid-input grids by P1) | sample grids and run_tests.sh |
| avl.h | P2 | own AVL tree |
| tracer.h | P3 | direction tables, turn rules, key, tracing loop |
