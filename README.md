# DSA Assignment 3 — F24-0947

**Student:** Arrayyan Khalid  
**Roll No:** F24-0947 | **Section:** A  
**Project:** Pharmacy Service Counter  
**Language:** C++17

## Description
A menu-free practical demonstration of a pharmacy counter using a linked-list FIFO queue, a stable priority queue built with a sorted linked list, a doubly linked deque, linear search, bubble sort, and binary search.

## Personalized values
- RR = 47, T = 4, U = 7
- N = 8 + (47 % 5) = 10
- IDs: 4701–4710
- Original priority: `((k * (7 + 2) + 4) % 3) + 1` = 2 for every k
- VIP ID = 4799, priority = 1
- Existing SearchID = 4708; MissingID = 4700

## Compile and run
### Windows (MinGW g++)
```bash
g++ -std=c++17 Source_Code/Assignment3.cpp -o Assignment3.exe
Assignment3.exe
```
### Linux / macOS
```bash
g++ -std=c++17 Source_Code/Assignment3.cpp -o Assignment3
./Assignment3
```

## Implemented structures and operations
- Singly linked queue: enqueue, dequeue, front, isEmpty, display, size and front/rear status.
- Sorted linked-list priority queue: stable insertion for equal priorities and remove/serve.
- Doubly linked deque: insertFront, insertRear, deleteFront, deleteRear, display.
- Linear search with comparison count.
- Bubble sort and binary search with low/mid/high trace and comparison count.

## Repository layout
- `Source_Code/Assignment3.cpp`
- `Screenshots/` — add original full-screen captures from your own computer.
- `Report/Assignment3_Report.pdf`

## Important submission note
The assignment sheet requires original screenshots showing the editor, source filename, running console, Windows taskbar and system clock in the same full-screen capture. Capture the actual program yourself; do not use sample or edited screenshots. Add a 3–4 line operation/input/output/explanation caption under every screenshot. Draw the priority queue after the first four insertions by hand.
