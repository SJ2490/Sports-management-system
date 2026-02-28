# Amity University Sports Management System (AmiSMS)

A console-based C application built as part of **CSCI215 – Data Structures and Algorithm** at **Amity University Dubai**.

---

## Project Overview

AmiSMS helps university administrators manage student sports participation, track facility usage, and find optimal routes between campus sports facilities. The system is entirely menu-driven and runs in the terminal.

---

## Data Structures & Algorithms Used

| Concept | How It's Applied |
|---|---|
| **Struct** | `Student` groups all student attributes into a single entity |
| **Arrays / 2D Arrays** | `studentList`, `playTime` (per student per sport), `facilityGraph` |
| **Weighted Graph (Adjacency Matrix)** | `facilityGraph` maps walking times between 8 campus facilities |
| **Insertion Sort** | Keeps `studentList` sorted by AUD ID on every insert — O(n) |
| **Binary Search** | Fast student lookup by ID — O(log n) |
| **Dijkstra's Algorithm** | Shortest walking path between any two facilities — O(f²) |
| **Greedy Nearest-Facility** | Suggests efficient activity routes across multiple facilities |

---

## Features

- **Add / Search / Remove** student records with validation
- **Record sports usage** by time-in and time-out (auto calculates minutes)
- **View total minutes per sport** aggregated across all students
- **Shortest path** between any two campus facilities (Dijkstra)
- **Plan Activities** — suggests the most efficient route to visit multiple facilities

---

## Campus Facilities Mapped

| # | Facility |
|---|---|
| 1 | Football Field |
| 2 | Indoor Complex |
| 3 | Basketball Court (Outdoor) |
| 4 | Cricket Nets |
| 5 | Tennis Court |
| 6 | Padel Court |
| 7 | Athletics Track |
| 8 | Gym |

---

## How to Compile & Run

```bash
# Compile
gcc sports_management.c -o sports_management

# Run
./sports_management
```
On Windows (MinGW):
```bash
gcc sports_management.c -o sports_management.exe
sports_management.exe
```

---

## Complexity Analysis

| Algorithm | Time Complexity | Space Complexity |
|---|---|---|
| Insertion Sort | O(n) per insert | O(1) |
| Binary Search | O(log n) | O(1) |
| Record Usage | O(1) | O(1) |
| Total Sport Minutes | O(n × s) | O(1) |
| Dijkstra's (Adjacency Matrix) | O(f²) | O(f) |
| Activity Planning | O(k × f²) | O(f) |

*n = students, s = sports, f = facilities, k = selected activities*

---

## Sample Output

```
===== AMITY UNIVERSITY SPORTS MANAGEMENT SYSTEM =====
1. Add Student
2. Record Usage
3. Search Student
4. Remove Student
5. View Shortest path between Facilities
6. Plan Activities
7. Minutes played per sport
8. Exit
Choice: 5

Select Source Facility:
1. Football Field
...
Shortest path from Basketball Court (Outdoor) to Gym:
Basketball Court (Outdoor) -> Athletics Track -> Gym
4.6 minutes
```

---

## Team

| Name | AUD ID | Contribution |
|---|---|---|
| Syed Faizan Shah | AUD31257 | System Design, Algorithms & Core Logic |
| Syed Jaabir | AUD31013 | Data Handling, Testing & Documentation |

---

## Improvements Over Original Submission

- Added bounds checking on sport selection input
- Added `MAX_STUDENTS` overflow check when adding students
- Added "No usage recorded yet" message in student search
- Improved output formatting with consistent column alignment
- Added comments throughout explaining each algorithm and data structure decision
