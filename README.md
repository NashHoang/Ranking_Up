# Leaderboard Ranking Program

## Overview

This program ranks players based on their levels using both **offline** and **online** algorithms. 
It processes player data and outputs the top-ranked players according to the specifications implemented in the project.

---

## Requirements

* C++17 compatible compiler (e.g., `g++`)
* `make` build system

---

## Building the Program

To compile the program, run:

```bash
make
```

This will:

* Compile all `.cpp` files into object files
* Link them together into an executable named **`main`**

---

## Running the Program

After building, run:

```bash
./main
```

---

## Custom Executable Name

You can change the output program name using the `PROG` variable:

```bash
make PROG=leaderboard
./leaderboard
```

---

## Rebuilding the Project

To clean and rebuild everything:

```bash
make rebuild
```

---

## Cleaning Up

To remove compiled files and the executable:

```bash
make clean
```

---

## Project Structure

* `main.cpp` → Entry point for running the program
* `Leaderboard.cpp / .hpp` → Ranking algorithms
* `Player.cpp / .hpp` → Player model
* `PlayerStream.cpp / .hpp` → Streaming interface for online ranking
* `Makefile` → Build configuration

---

## Notes

* The program modifies input data **in-place** for efficiency.
* Offline algorithms require all player data upfront.
* Online algorithms process players as a **stream**, maintaining only the top results.

---

## Troubleshooting

**Compilation errors?**

* Ensure you're using `g++` with C++17 support:

  ```bash
  g++ --version
  ```

**Executable not found?**

* Make sure `make` completed successfully
* Check that `main` (or your custom `PROG`) exists in the directory

---

## Example Workflow

```bash
make
./main
make clean
```

---

