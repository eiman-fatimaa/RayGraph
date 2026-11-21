# Beam Routing Path Validation System (DSA Assignment 2)
Optical table layout checker: traces a laser and beam splitters on a grid using our own queue and our own AVL tree, then prints a PASS or FAIL report.

Links
- Report (Google Doc): https://docs.google.com/document/d/1Uy81y7kw2P4flDu9pxX8mBgFHMY5rAqHUPthUXyPNus/edit?tab=t.0
- Drive folder (slides and final files): https://drive.google.com/drive/u/0/folders/1H4VhpUqpcS6XUgssUJQ7fsT5hLmE7Xla
- Code: https://github.com/eiman-fatimaa/Beam-Routing-Path-Validation-System

Files and owners
- P1: queue.h, grid.h, report.h
- P2: avl.h
- P3: tracer.h
- P4: main.cpp, baseline.h, tests/, README.md

Compile: g++ -std=c++11 -Wall -o beam main.cpp
Run: ./beam tests/some_grid.txt

Rules: one header file per person, no separate .cpp files, no standard containers (vector, string, queue, map) in the assessed code. Always git pull before you push.
