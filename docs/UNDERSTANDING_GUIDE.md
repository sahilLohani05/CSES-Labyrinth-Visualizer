# Understanding the CSES Labyrinth Visualizer

Use this order to understand the project without getting lost in SFML details.

## 1. Start with the command-line solution

Read:

1. `src/cli_main.cpp`
2. `include/Maze.hpp`
3. `include/LabyrinthSolver.hpp`
4. `src/LabyrinthSolver.cpp`

The CLI and visualizer use the same solver. If the CLI algorithm is correct,
the visualizer is only responsible for displaying its states.

## 2. Core BFS state

BFS keeps:

- A queue of cells waiting to be processed
- A `visited` array
- A parent cell for every discovered cell
- The move used to reach every discovered cell

The direction order is:

```text
D, R, U, L
```

Any valid order gives a shortest path. The order only decides which shortest
path is selected when several have equal length.

## 3. Why snapshots are used

A normal BFS finishes almost instantly. The screen would only show the final
answer.

The solver therefore saves a `BfsSnapshot` after meaningful operations:

- A cell is removed from the queue
- A new cell is discovered
- One shortest-path cell is revealed
- The search finishes

The visualizer changes `snapshotIndex_` instead of rerunning one line of BFS at
a time. This makes forward and backward stepping reliable.

## 4. Maze model

`Maze` owns the actual labyrinth. The solver never edits it.

Important methods:

```cpp
bool isPassable(Cell cell) const;
int index(Cell cell) const;
void toggleWall(Cell cell);
void setStart(Cell cell);
void setTarget(Cell cell);
```

The two-dimensional cell `(row, col)` becomes a one-dimensional index using:

```cpp
row * cols + col
```

## 5. Path reconstruction

When BFS discovers a cell, it stores:

```cpp
parent[next] = current;
moveFromParent[next] = direction;
```

After reaching `B`, the solver walks backward from `B` to `A`, collects the
moves, and reverses them.

## 6. Visualizer loop

Read these functions in order:

1. `Visualizer::run()`
2. `Visualizer::processEvents()`
3. `Visualizer::update()`
4. `Visualizer::render()`
5. `Visualizer::drawGrid()`
6. `Visualizer::drawSidePanel()`

The loop repeatedly:

```text
handle input -> advance animation -> draw current snapshot
```

## 7. Pixel font

The project intentionally has no `.ttf` dependency. `PixelFont.cpp` stores each
letter as seven rows of five bits and draws every active bit as a small SFML
rectangle.

This avoids missing-font failures and keeps the repository self-contained.

## 8. Tests worth reading

Read `tests/test_solver.cpp` after the solver. The random-maze test compares the
project's path length with a second independent BFS implementation. This is
stronger than only checking a few expected outputs.

## 9. Interview explanation

A strong 30-second explanation is:

> I separated the BFS algorithm from SFML rendering. The solver records
> immutable search snapshots containing the frontier, processed cells, current
> node, queue size, and result. The visualizer plays those snapshots forward or
> backward, while the same solver is reused by a CSES-compatible CLI and tested
> against an independent BFS on deterministic random mazes.

## 10. Estimated learning time

- Maze and BFS: 35 minutes
- Parent-based reconstruction: 20 minutes
- Snapshot architecture: 25 minutes
- SFML event and rendering loop: 40 minutes
- Pixel font and UI controls: 20 minutes
- Tests and personal modification: 30 minutes

Total: about 2.5 to 3 hours.
