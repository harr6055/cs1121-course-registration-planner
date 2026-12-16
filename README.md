# cs1121-course-registration-planner

# University Course and Registration Planner (CS1121)

A console-based C++ application for Computer Science II (`CS1121`) that simulates a university course catalog, prerequisite tracking, student registration, and automated waitlists using real CS courses and prerequisites.

## Data Structures and Algorithms Used
- **Binary Search Tree (`CourseBST`):** Indexes courses by Course ID for $O(\log n)$ average-case search and inorder traversal.
- **Singly Linked List (`LinkedList`):** Tracks each student's completed and enrolled courses dynamically.
- **FIFO Queue (`WaitlistQueue`):** Manages course waitlists when a class is full and automatically enrolls the next student in line when a seat opens.
- **Directed Graph & Recursive DFS (`PrereqGraph`):** Models course prerequisites as directed edges, prints multi-level prerequisite chains, enforces prerequisite checks on enrollment, and detects circular prerequisite loops.
- **Merge Sort (`mergeSort`):** Sorts the course catalog either by Course ID or alphabetically by Course Title.

## How to Compile and Run
Open `main.cpp` in any C++ IDE (with C++11 or newer enabled) and build/run the project, or compile from a terminal with `g++`:

```bash
g++ -std=c++17 main.cpp -o planner
./planner
