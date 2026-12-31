# Object-Oriented Programming

Semester 2 C++ labs, assignments, homework, and quizzes.

## Labs

| Lab | Focus |
| --- | --- |
| [Lab 1](Lab_ManualsCpp/Solutions/Sol.Manual01/) | Pointers, references, and ownership of allocated memory |
| [Lab 2](Lab_ManualsCpp/Solutions/Sol.Manual02/Lab02-Tasks.cpp) | Array and C-string functions |
| [Lab 3](Lab_ManualsCpp/Solutions/Sol.Manual03/) | Resizable arrays and matrices, including `unique_ptr` |
| [Lab 4](Lab_ManualsCpp/Solutions/Sol.Manual04/LAB04-TASKS.cpp) | Default, parameterized, and copy constructors |
| [Lab 5](Lab_ManualsCpp/Solutions/Sol.Manual05/25L-3022.cpp) | A date class with private data |
| [Lab 6](Lab_ManualsCpp/Solutions/Sol.Manual06/LAB06-TASK01.cpp) | `const` member functions and passing objects |
| [Lab 7](Lab_ManualsCpp/Solutions/Sol.Manual07/LAB07_TASKS.cpp) | Constructors, setters, and getters |
| [Lab 8](Lab_ManualsCpp/Solutions/Sol.Manual08/LAB08_TASKS.cpp) | Static members and operator overloading |
| [Lab 9](Lab_ManualsCpp/Solutions/Sol.Manual09/) | Arithmetic and comparison operators, friend functions and classes |
| [Lab 11](Lab_ManualsCpp/Solutions/Sol.Manual11/LAB11_TASKS.cpp) | Multi-level, multiple, and hierarchical inheritance |
| [Lab 12](Lab_ManualsCpp/Solutions/Sol.Manual12/LAB12_TASKS.cpp) | Virtual functions and overriding |
| [Lab 13](Lab_ManualsCpp/Solutions/Sol.Manual13/LAB13_TASKS.cpp) | Virtual inheritance and exception handling |
| [Lab 14](Lab_ManualsCpp/Solutions/Sol.Manual14/LAB14_TASKS.cpp) | Templates and custom exceptions |

The `LAB10-TASKS.cpp` files are empty starter programs. The handouts for all 14 labs are in [Manuals](Lab_ManualsCpp/Manuals/).

## Assignments and practice

| Work | Program |
| --- | --- |
| [Assignment 1](OOP_AssignmentsCpp/Assignment_01/Solution/) | Menu sorting and search, a shopping cart, a jagged array, and a thesaurus |
| [Assignment 2](OOP_AssignmentsCpp/Assignment_02/) | `Rational`, `MyString`, and `CalendarDate` classes |
| [Assignment 3](OOP_AssignmentsCpp/Assignment_03/25L-3022_A3_Q1.cpp) | `Address`, `Course`, `Professor`, and `Student` classes with dynamic C-strings |
| [Homework](OOP_AssignmentsCpp/HomeWork/) | C-string searching and an array class |
| [Quizzes](OOP_AssignmentsCpp/Quizes/) | Counting traps in a grid and a team member class |

## Build one file

From this folder in Git Bash:

```bash
g++ -std=c++17 Lab_ManualsCpp/Solutions/Sol.Manual04/LAB04-TASKS.cpp -o constructors.exe
./constructors.exe
```

Watch the printed messages to see when each constructor and destructor runs. [Back to all semesters](../../README.md)
