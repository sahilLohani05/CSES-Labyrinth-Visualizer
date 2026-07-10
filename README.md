# CSES Labyrinth BFS Visualizer

An interactive C++17 and SFML visualizer for the **CSES Labyrinth** problem.
It animates breadth-first search, shows the frontier and processed cells,
reconstructs the shortest path, and prints the same `YES / NO`, distance, and
move string required by CSES.

## Why this project is different

This is not only an animation. The project separates the algorithm from the
rendering layer:

- `labyrinth_core` contains the maze model and BFS solver.
- `LabyrinthVisualizer` consumes immutable BFS snapshots.
- `labyrinth_cli` is a normal CSES-compatible command-line solution.
- `labyrinth_tests` verifies correctness independently of SFML.
- GitHub Actions builds and tests the repository on Windows and Linux.

No image, font, or audio assets are required. The interface uses a custom 5x7
pixel font rendered with SFML rectangles, so there is no missing-font runtime
failure.

## Features

- BFS exploration animated step by step
- Shortest-path reconstruction
- Play, pause, next-step, and previous-step controls
- Adjustable animation speed
- Real-time explored-node and queue-size statistics
- Solvable and impossible sample labyrinths
- Random guaranteed-solvable labyrinth generation
- Interactive wall editor
- Move `A` and `B` with mouse modifiers
- Load a CSES-format labyrinth from `data/labyrinth.txt`
- CSES-compatible CLI executable
- Automated solver tests, including 100 randomized mazes
- No separately installed SFML SDK required

## Visual states

- **White**: unseen open cell
- **Blue**: discovered cell currently in the BFS frontier
- **Purple**: processed cell
- **Orange outline**: current cell being expanded
- **Green**: reconstructed shortest path
- **Dark grey**: wall
- **A / B**: start and target

## Controls

| Control | Action |
|---|---|
| `Space` | Play or pause |
| `N` or `Right Arrow` | One step forward |
| `P` or `Left Arrow` | One step backward |
| `R` | Reset animation |
| `G` | Generate a random solvable maze |
| `1` | Load solvable sample |
| `2` | Load no-path sample |
| `L` | Load `data/labyrinth.txt` |
| `C` | Clear internal walls |
| `Up / Down` | Increase or decrease speed |
| Left click | Toggle a wall |
| Right click | Erase a wall |
| `Shift + Left click` | Move start `A` |
| `Ctrl + Left click` | Move target `B` |
| `Escape` | Exit |

The main actions are also available as clickable buttons.

## Windows setup for your GCC 15.2 installation

Requirements:

- CMake 3.28 or newer
- Git
- MinGW `g++`

Open PowerShell in the project root and run:

```powershell
Set-ExecutionPolicy -Scope Process Bypass
.\scripts\build_windows.ps1
```

The script performs a clean build, downloads SFML 3.1.0 source, compiles SFML
with the same compiler as the project, runs all automated tests, and copies any
remaining runtime DLL from the exact MinGW installation used by `g++`.

Run the visualizer:

```powershell
.\scripts\run_windows.ps1
```

Or directly:

```powershell
.\build\bin\LabyrinthVisualizer.exe
```

### Manual Windows build

```powershell
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
.\build\bin\LabyrinthVisualizer.exe
```

The first configuration takes longer because CMake downloads and compiles
SFML from source.

## Run the CSES command-line solution

After building:

```powershell
Get-Content .\data\labyrinth.txt | .\build\bin\labyrinth_cli.exe
```

Expected output format:

```text
YES
32
DDRRDDDRRRRDDDRRRRRRRDRRUUURRDDD
```

When no path exists:

```text
NO
```

## Input file format

Edit `data/labyrinth.txt` using the normal CSES format:

```text
n m
row 1
row 2
...
row n
```

Supported symbols:

- `#` wall
- `.` open cell
- `A` start
- `B` target

For readability, the visualizer accepts dimensions from `3 x 3` through
`40 x 60`. The original CSES solver concept is unchanged.

## Project structure

```text
CSES_Labyrinth_Visualizer/
├── .github/workflows/ci.yml
├── data/labyrinth.txt
├── docs/UNDERSTANDING_GUIDE.md
├── include/
│   ├── LabyrinthSolver.hpp
│   ├── Maze.hpp
│   ├── PixelFont.hpp
│   └── Visualizer.hpp
├── scripts/
│   ├── build_windows.ps1
│   └── run_windows.ps1
├── src/
│   ├── LabyrinthSolver.cpp
│   ├── Maze.cpp
│   ├── PixelFont.cpp
│   ├── Visualizer.cpp
│   ├── cli_main.cpp
│   └── main.cpp
├── tests/test_solver.cpp
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## Architecture

### 1. `Maze`

Owns the grid, dimensions, start, and target. It validates CSES input and
supports editing operations.

### 2. `LabyrinthSolver`

Runs BFS and records snapshots. Each snapshot contains:

```cpp
struct BfsSnapshot {
    std::vector<CellState> states;
    Cell current;
    std::size_t queueSize;
    int exploredCount;
    bool finished;
    bool found;
};
```

The solver has no SFML dependency, making it easy to test.

### 3. `Visualizer`

Handles input, timing, rendering, grid editing, buttons, and snapshot playback.
It does not implement BFS itself.

### 4. `PixelFont`

Draws text using a built-in 5x7 bitmap representation. This keeps the project
self-contained and avoids external `.ttf` files.

## BFS logic

1. Put `A` in a queue and mark it visited.
2. Remove one cell from the queue.
3. Visit its passable, unvisited neighbours.
4. Store each neighbour's parent and direction.
5. Stop when `B` is reached.
6. Follow parent links from `B` back to `A`.
7. Reverse the collected moves to obtain the shortest path.

Because BFS explores an unweighted graph level by level, the first route to
`B` has minimum length.

## Correctness checks included

The test executable verifies:

- A known CSES-style maze
- A unique corridor with the exact path `RRRR`
- An impossible maze
- Final snapshot consistency
- Invalid-input rejection
- 100 deterministic random mazes
- Path validity and shortest distance against a separate BFS implementation

Run tests manually:

```powershell
ctest --test-dir build --output-on-failure
```

## Resume description

**CSES Labyrinth BFS Visualizer | C++, SFML, CMake**

- Built an interactive BFS visualizer for the CSES Labyrinth problem with
  step-forward, step-backward, pause, speed control, and editable maze support.
- Designed a snapshot-based animation architecture that separates the tested
  shortest-path algorithm from SFML rendering and input handling.
- Implemented parent-based path reconstruction, queue and exploration metrics,
  a CSES-compatible CLI, randomized correctness tests, and cross-platform CI.

## Technologies

C++17, SFML 3.1, CMake, STL, BFS, Graph Algorithms, OOP, Unit Testing,
GitHub Actions
