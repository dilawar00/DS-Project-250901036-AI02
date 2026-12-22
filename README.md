# Student Roll-Number Search System: Performance Comparison (Stack vs. BST vs. Hash Table)

**Course:** 209111 – Data Structures (Fall 2026)  
**Institution:** Institute of Space Technology (IST), Islamabad  
**Instructor:** Hashim Ayub  
**Student:** Dilawar Afraz (`250901036`) — Section `AI-02`  
**Repository:** `https://github.com/dilawar00/DS-Project-250901036-AI02`

---

## Project Overview
This project implements and benchmarks three distinct data structures from scratch in C++ to solve the exact same problem: **searching student records by Roll Number** across a shuffled dataset of **75,000 records** (`students_75k.csv`).

### Data Structures Compared
1. **Array-based Stack (`stack.h`)** – LIFO linear search baseline ($O(n)$)
2. **Binary Search Tree (`Bst.h`)** – Hierarchical tree search ($O(\log n)$ average)
3. **Hash Table (`hashtable.h`)** – Open-addressing / prime-sized table ($M = 100,003$) for constant-time lookup ($O(1)$ average)

---

## Dataset Schema (`students_75k.csv`)
Generated using `generate_data.cpp` with **75,000 randomized student records**:
- `RollNo` (Integer, `2500001` to `2575000`, shuffled randomly)
- `Name` (String, e.g., `Student_45189`)
- `CGPA` (Float, `2.00` to `4.00`)

---

## Repository Structure
- `stack.h` – Custom ArrayStack implementation
- `Bst.h` – Custom Binary Search Tree implementation
- `hashtable.h` – Custom Hash Table implementation
- `generate_data.cpp` – Dataset generator for 75,000 shuffled records
- `main.cpp` – Benchmarking driver (loads CSV and runs 50,000 repeated search iterations for measurable timing)
- `.gitignore` – Excludes compiled binaries (`.exe`) and large raw datasets

---

## Build & Run Instructions
1. **Generate the dataset:**
   ```bash
   g++ generate_data.cpp -o generate_data
   ./generate_data
   ```
2. **Compile and run the benchmark driver:**
   ```bash
   g++ main.cpp -o main
   ./main
   ```
3. Enter any Roll Number (e.g., `2500009`) to compare exact comparison counts and execution time across all three structures. Enter `0` to exit.

---

## Summary Benchmark Table
*(Dataset: 75,000 records | Target Roll No: `2500009` (`Student_45189`, CGPA: `3.66`) | Timing measured over `50,000` repeated search runs on Windows using `std::chrono::high_resolution_clock`)*

| Data Structure | Time Complexity (Avg) | Comparisons (Single Search) | Total Time (50,000 Runs) | Approx. Time (ms) |
| :--- | :---: | :---: | :---: | :---: |
| **Stack** | $O(n)$ | 29,812 | 3,506,682 us | ~3,506.68 ms |
| **BST** | $O(\log n)$ | 12 | 2,013 us | ~2.01 ms |
| **Hash Table** | $O(1)$ | 1 | 1,000 us | ~1.00 ms |

### Verdict
- **Best Performance:** **Hash Table** (1 comparison, ~1.00 ms for 50,000 runs — over **3,500x faster** than Stack).
- **Worst Performance:** **Stack** (29,812 comparisons, ~3,506.68 ms for 50,000 runs due to linear LIFO scanning).
