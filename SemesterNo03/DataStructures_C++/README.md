# Data Structures

Semester 3 C++ labs, assignments, and practice implementations.

## Find a topic

| Topic | Practice | Labs |
| --- | --- | --- |
| Dynamic arrays | [ArrayList](DS_PracticeCpp/Implementations/ArrayList.cpp) | [Lab 1](Lab_ManualsCpp/Solutions/SOL.LabManual01.cpp) uses a parking grid |
| Linked lists | [Singly linked](DS_PracticeCpp/Implementations/LinkedList.cpp), [doubly linked](DS_PracticeCpp/Implementations/doublyLinkedList.cpp), [circular](DS_PracticeCpp/Implementations/CircularLinkedList.cpp) | [Lab 2](Lab_ManualsCpp/Solutions/SOL.LabManual02.cpp) links train compartments. [Lab 3](Lab_ManualsCpp/Solutions/SOL.LabManual03.cpp) builds a circular playlist |
| Stacks | [Linked stack](Mids2/Stacks/StackImp.cpp), [bracket matching](Mids2/Stacks/validParenthesis.cpp) | [Lab 4](Lab_ManualsCpp/Solutions/SOL.LabManual04.cpp) includes a stack with constant-time `getMin` |
| Queues | [Circular array and linked queues](DS_PracticeCpp/Implementations/WaqasRanaQueue.cpp) | |
| Binary search trees | [BST](Mids2/BST/BstImp.cpp) | [Lab 7](Lab_ManualsCpp/Solutions/SOL.LabManual07.cpp) covers insert, search, and removal |
| AVL trees | [AVL](Mids2/AVL/AVLimp.cpp) | [Lab 8](Lab_ManualsCpp/Solutions/SOL.LabManual08.cpp) prints each LL, LR, RL, or RR rotation |
| Heaps | | [Lab 10](Lab_ManualsCpp/Solutions/SOL.LabManual10.cpp) has a template min-heap and heap sort |
| Hash tables | [Bucketed hash table](DS_PracticeCpp/Implementations/hashmaps.cpp) | [Lab 11](Lab_ManualsCpp/Solutions/SOL.LabManual11.cpp) compares chaining with linear and quadratic probing |
| Graphs | [Adjacency matrix](DS_PracticeCpp/Implementations/Finals/graphs.cpp) | Labs 12 and 13, listed below |

[MasterMidsPrep.cpp](DS_PracticeCpp/Implementations/MasterMidsPrep.cpp) collects list, stack, and queue implementations in one file for midterm revision.

## Graph labs

| File | Problem |
| --- | --- |
| [Lab 12, task 1](Lab_ManualsCpp/Solutions/SOL.LabManual12/task1.cpp) | Road distances in an adjacency matrix |
| [Lab 12, task 2](Lab_ManualsCpp/Solutions/SOL.LabManual12/task2.cpp) | Mutual friends using adjacency lists |
| [Lab 12, task 3](Lab_ManualsCpp/Solutions/SOL.LabManual12/task3.cpp) | Cycle, connectivity, and tree checks on a cable network |
| [Lab 12, task 4](Lab_ManualsCpp/Solutions/SOL.LabManual12/task4.cpp) | Island sizes on a grid with an explicit stack |
| [Lab 13, task 1](Lab_ManualsCpp/Solutions/Sol.LabManual13/task1.cpp) | Shortest campus path with BFS |
| [Lab 13, task 2](Lab_ManualsCpp/Solutions/Sol.LabManual13/task2.cpp) | Maze escape with BFS on a grid |
| [Lab 13, task 3](Lab_ManualsCpp/Solutions/Sol.LabManual13/task3.cpp) | Course prerequisites with topological sort |
| [Lab 13, task 4](Lab_ManualsCpp/Solutions/Sol.LabManual13/task4.cpp) | Two-team split with a bipartite check |

## Assignments

| File | Program |
| --- | --- |
| [Assignment 1, Q1](DS_AssignmentsCpp/Solutions/Assignment1/25L-3022_QuestionNo01.cpp) | Recruitment pipeline |
| [Assignment 1, Q2](DS_AssignmentsCpp/Solutions/Assignment1/25L-3022_QuestionNo02.cpp) | Cloning a linked list with random pointers |
| [Assignment 2, Q1](DS_AssignmentsCpp/Solutions/Assignment2/25L-3022_Q1.cpp) | CodeSentry, a small C++ file analyzer and integer interpreter |
| [Assignment 2, Q2](DS_AssignmentsCpp/Solutions/Assignment2/25L-3022_Q2.cpp) | CodeArena, a circular coding tournament |
| [Assignment 3](DS_AssignmentsCpp/Solutions/Assignment3/25L-3022_BST.cpp) | Shuttle schedule stored in a BST |

## Build one file

From this folder in Git Bash:

```bash
g++ -std=c++17 DS_PracticeCpp/Implementations/Finals/graphs.cpp -o graph-demo.exe
./graph-demo.exe
```

The demo adds edges 0–1 and 1–2 to a five-vertex undirected graph, removes 0–1, and prints the adjacency matrix. Only the entries for 1–2 and 2–1 remain set.

`CircularDoublyLL.cpp` and `SOL.LabManual13.cpp` are empty. The Lab 13 solutions are in the `Sol.LabManual13` folder. [Back to all semesters](../../README.md)
