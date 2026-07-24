# CSES Labyrinth Visualizer

An interactive visualization of the **CSES Labyrinth** problem implemented in **C++** using **SFML**. The application demonstrates how **Breadth-First Search (BFS)** explores a maze to find the shortest path from the starting point **A** to the destination **B**.

---

## Overview

This project reads a maze from a text file, validates the input, performs BFS to compute the shortest path, and visualizes the search process step-by-step. The visualization allows users to observe how BFS expands level by level before reconstructing the shortest path.

The project was built to strengthen understanding of graph traversal algorithms and to provide an intuitive visualization of BFS in action.

---

## Features

- Interactive BFS visualization
- Reads maze input from a text file
- Automatic maze validation
- Shortest path reconstruction
- Step-by-step exploration using keyboard controls
- Displays search statistics in the terminal
- Clean SFML-based graphical interface

---

## Controls

| Key | Action |
|------|--------|
| **N** | Advance one BFS layer |
| **R** | Reset the visualization |
| **Esc** | Exit the application |

---

## Input Format

The maze is read from `maze.txt`.

### Symbols

| Symbol | Meaning |
|---------|---------|
| `#` | Wall |
| `.` | Empty cell |
| `A` | Starting position |
| `B` | Destination |

### Example

```text
############
#A...#.....#
#.#..#.###.#
#.#......#B#
#.######...#
#..........#
############
```

---

## Algorithm

The application uses **Breadth-First Search (BFS)**.

### Steps

1. Read and validate the maze.
2. Locate the start (`A`) and destination (`B`).
3. Perform BFS from the start.
4. Record the parent of every visited cell.
5. Reconstruct the shortest path.
6. Visualize BFS layer by layer.
7. Highlight the final shortest path.

---

## Time Complexity

| Operation | Complexity |
|-----------|------------|
| BFS | **O(R × C)** |
| Path Reconstruction | **O(R × C)** |
| Space Complexity | **O(R × C)** |

where

- **R** = Number of rows
- **C** = Number of columns

---

## Project Structure

```text
CSES_Labyrinth_Visualizer/
│
├── labyrinth_visualizer.cpp
├── maze.txt
├── README.md
└── .gitignore
```

---

## Building

### Requirements

- C++17 compatible compiler
- SFML 2.6+
- MSYS2 UCRT64 (recommended on Windows)

Compile using:

```bash
g++ labyrinth_visualizer.cpp -o labyrinth_visualizer.exe \
-lsfml-graphics \
-lsfml-window \
-lsfml-system
```

---

## Running

Ensure that `maze.txt` is present in the same directory as the executable.

Run:

```bash
./labyrinth_visualizer.exe
```

---

## Sample Output

The terminal displays:

- Start position
- Destination position
- Number of discovered cells
- Shortest distance
- Shortest path
- Current visualization phase

A graphical window simultaneously visualizes the BFS traversal and final shortest path.

---

## Future Improvements

- DFS visualization
- Dijkstra's Algorithm visualization
- A* Search visualization
- Adjustable animation speed
- Random maze generation
- Interactive maze editor
- Multiple pathfinding algorithms for comparison

---

## Technologies Used

- C++
- SFML
- Breadth-First Search (BFS)
- Standard Template Library (STL)

---

## Author

**Sahil Lohani**

IIT (BHU) Varanasi