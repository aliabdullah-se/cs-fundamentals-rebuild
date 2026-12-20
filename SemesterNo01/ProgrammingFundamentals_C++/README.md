# Programming Fundamentals

Semester 1 C++ assignments, lab handouts, and practice programs. Build one runnable exercise at a time.

## Browse the coursework

| Area | Examples |
| --- | --- |
| [Assignment 1](PF_AssignmentsCpp/PF-Assignment_01/) | Menus, arithmetic, and character classification |
| [Assignment 2](PF_AssignmentsCpp/PF-Assignment_02/) | Loops, pattern drawing, and weighted averages |
| [Assignment 3](PF_AssignmentsCpp/PF-Assignment_03/) | Array compaction, sorted merge, and waiting-time calculations |
| [Assignment 4](PF_AssignmentsCpp/PF-Assignment_04/) | Matrices, substring search, and run-length encoding |
| [Lab handouts](Lab_ManualsCpp/Lab%20Manuals%20PF/) | Numbered PDFs for the course |
| [Lab solutions](Lab_ManualsCpp/Solution%20Manuals/) | Worked examples and source files |

## Build a practice program

From this folder in Git Bash, compile the sorted-array merge exercise.

```bash
g++ -std=c++17 -Wall -Wextra PF_AssignmentsCpp/PF-Assignment_03/25L_3022_Q3.cpp -o merge-demo.exe
./merge-demo.exe
```

For the first array, enter a size of `3` and the values `1 3 5`. For the second, enter a size of `3` and the values `2 4 6`. The merged result is `1 2 3 4 5 6`.
