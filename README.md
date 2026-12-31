# CS Fundamentals Rebuild

![Semester 1 · C++ fundamentals  /  Semester 2 · Classes and objects  /  Semester 3 · Data structures](.github/images/guide.svg)

A collection of my university coding assignments, labs, and practice exercises. I use the lab manuals and solutions to review the concepts and strengthen my programming fundamentals.

**Student** Ali Abdullah · **Roll number** 25L-3022

## Coursework

| Semester | Course | Material |
| --- | --- | --- |
| 1 | [Programming Fundamentals](SemesterNo01/ProgrammingFundamentals_C%2B%2B) | C++ basics, input validation, loops, arrays, and file handling |
| 2 | [Object-Oriented Programming](SemesterNo02/ObjectOrientedProgramming_C%2B%2B) | Classes, constructors, pointers, and object ownership |
| 3 | [Data Structures](SemesterNo03/DataStructures_C%2B%2B) | Lists, stacks, queues, trees, heaps, hash tables, and graphs |

Each course has an exercise index: [Programming Fundamentals](SemesterNo01/ProgrammingFundamentals_C%2B%2B/README.md), [Object-Oriented Programming](SemesterNo02/ObjectOrientedProgramming_C%2B%2B/README.md), and [Data Structures](SemesterNo03/DataStructures_C%2B%2B/README.md).

## Build and run an example

From the repository root in Git Bash, use a C++17 compiler to build one source file at a time. Each runnable exercise has its own `main`.

```bash
g++ -std=c++17 -Wall -Wextra \
  SemesterNo03/DataStructures_C++/StandardTemplateLibrary/STL1_Vectors.cpp \
  -o vector-demo.exe
./vector-demo.exe
```

The vector demo prints examples of appending, fill construction, initializer lists, and copying.

Several practice files contain more than one demo. Select the variant with a compiler flag.

| File | Default demo | Variant |
| --- | --- | --- |
| `Sol.LabManual13.cpp` | Library records | `-DSERVICE_RECORD_DEMO` for vehicle service records |
| `LinkedList.cpp` | Linked list with insertion, removal, and search | `-DLINKED_LIST_DEMO=1` or `-DLINKED_LIST_DEMO=2` for the earlier examples |
| `WaqasRanaQueue.cpp` | Circular array queue | `-DLINKED_QUEUE_DEMO` for the linked queue |

## Pick a practice exercise

- **Stacks.** Start with [validParenthesis.cpp](SemesterNo03/DataStructures_C%2B%2B/Mids2/Stacks/validParenthesis.cpp). Compare `([])` with `([)]`. Which closing character first disagrees with the top of the stack?
- **Vectors.** In [STL1_Vectors.cpp](SemesterNo03/DataStructures_C%2B%2B/StandardTemplateLibrary/STL1_Vectors.cpp), compare fill construction with an initializer list. Predict what each loop prints.
- **Queues.** Build the array and linked versions below. Watch the front and rear markers when the final item leaves.

## Compare two queue implementations

Build the same source twice in Git Bash. Run both executables and follow the built-in enqueue and dequeue examples in each main function. Compare how the array reuses slots with how the linked version handles its last node.

```bash
src=SemesterNo03/DataStructures_C++/DS_PracticeCpp/Implementations/WaqasRanaQueue.cpp
g++ -std=c++17 "$src" -o array-queue.exe
g++ -std=c++17 -DLINKED_QUEUE_DEMO "$src" -o linked-queue.exe
```

[Sol.LabManual13.cpp](SemesterNo01/ProgrammingFundamentals_C%2B%2B/Lab_ManualsCpp/Solution%20Manuals/Sol.LabManual13.cpp) · [LinkedList.cpp](SemesterNo03/DataStructures_C%2B%2B/DS_PracticeCpp/Implementations/LinkedList.cpp) · [WaqasRanaQueue.cpp](SemesterNo03/DataStructures_C%2B%2B/DS_PracticeCpp/Implementations/WaqasRanaQueue.cpp)
