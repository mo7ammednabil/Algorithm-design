# Student Management and Ranking System

A simple console-based C++17 program for managing students and ranking them by grade.

## Features
- Add, update, delete students
- Search by ID using **Binary Search** (on a copy sorted by ID)
- Search by name using **Linear Search**
- Sort students by grade (highest first) using **Bubble Sort**
- Sort by grade using **Quick Sort** (menu option 10)
- Display top 10 students
- Compare execution time of **Bubble Sort** vs **Merge Sort** on random data (1000, 5000, 10000 students)
- Saves data to `students.txt` and loads it on startup

## Project Structure
- `main.cpp` - menu, input/output, file handling, program flow
- `student.h` - `Student` struct definition
- `algorithms.h` - function declarations for sorting/searching
- `algorithms.cpp` - implementations of Bubble Sort, Merge Sort, Quick Sort, Linear Search, Binary Search

## Compile
Make sure you have a C++17 compiler (like `g++`) installed.

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o student_system main.cpp algorithms.cpp
```

## Run
```bash
./student_system
```

The program reads/writes `students.txt` in the current working directory.

## Data Format
Each student is stored as one line in `students.txt`:
```
id|name|grade
```

## Algorithms (with Time Complexity)

### 1. Bubble Sort (main sorting algorithm)
- **What it does:** Repeatedly compares adjacent elements and swaps them if they are in the wrong order. After each pass, the next largest element "bubbles" into place. This program sorts by grade in descending order.
- **Time complexity:**
  - Best case: `O(n)` (when already sorted, with the early-exit optimization)
  - Average case: `O(n^2)`
  - Worst case: `O(n^2)`
- **Space complexity:** `O(1)` (in-place)

### 2. Merge Sort (used only for comparison)
- **What it does:** Divides the list into halves, recursively sorts each half, then merges the sorted halves back together.
- **Time complexity:**
  - Best/Average/Worst case: `O(n log n)`
- **Space complexity:** `O(n)` (needs extra arrays during merge)

### 3. Binary Search (search by ID)
- **What it does:** Works on a list sorted by ID. It checks the middle element, then keeps only the left or right half, repeating until the ID is found or the range is empty.
- **Time complexity:**
  - Best case: `O(1)`
  - Average/Worst case: `O(log n)`
- **Space complexity:** `O(1)` (iterative)
- **Note:** The program sorts a *copy* of the student list by ID before running binary search.

### 4. Linear Search (search by name)
- **What it does:** Checks each student one by one until it finds a matching name.
- **Time complexity:**
  - Best case: `O(1)`
  - Average/Worst case: `O(n)`
- **Space complexity:** `O(1)`

### 5. Quick Sort (menu option 10)
- **What it does:** Partitions students into grades above, equal to, and below a middle-element pivot, then sorts the remaining partitions in descending order.
- **Time complexity:** Typically `O(n log n)`, worst case `O(n^2)`.
- **Space complexity:** `O(log n)` stack space due to recursing on the smaller partition.
- **Note:** Equal grades may change relative order. Option 10 saves the sorted list.

## Notes
- IDs must be unique and positive.
- Grades must be between 0 and 100.
- Invalid input is handled so the program does not crash.
- For the timing comparison (menu option 8), the program generates random student data and sorts copies so the original data is not changed.
