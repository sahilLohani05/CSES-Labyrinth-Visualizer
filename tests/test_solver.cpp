#include "LabyrinthSolver.hpp"
#include "Maze.hpp"

#include <array>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

Cell applyMove(Cell cell, char move) {
    if (move == 'D') {
        ++cell.row;
    } else if (move == 'R') {
        ++cell.col;
    } else if (move == 'U') {
        --cell.row;
    } else if (move == 'L') {
        --cell.col;
    } else {
        throw std::runtime_error("Path contains an invalid move.");
    }
    return cell;
}

void validatePath(const Maze& maze, const std::string& path) {
    Cell cursor = maze.start();

    for (char move : path) {
        cursor = applyMove(cursor, move);
        require(maze.inBounds(cursor), "Path moved outside the maze.");
        require(maze.isPassable(cursor), "Path moved through a wall.");
    }

    require(cursor == maze.target(), "Path did not finish at B.");
}

int independentShortestDistance(const Maze& maze) {
    std::queue<Cell> queue;
    std::vector<int> distance(
        static_cast<std::size_t>(maze.rows() * maze.cols()),
        -1
    );

    queue.push(maze.start());
    distance[static_cast<std::size_t>(maze.index(maze.start()))] = 0;

    constexpr std::array<int, 4> dr{1, 0, -1, 0};
    constexpr std::array<int, 4> dc{0, 1, 0, -1};

    while (!queue.empty()) {
        const Cell current = queue.front();
        queue.pop();

        if (current == maze.target()) {
            return distance[static_cast<std::size_t>(maze.index(current))];
        }

        for (std::size_t direction = 0; direction < dr.size(); ++direction) {
            const Cell next{current.row + dr[direction], current.col + dc[direction]};
            if (!maze.inBounds(next) || !maze.isPassable(next)) {
                continue;
            }

            const int index = maze.index(next);
            if (distance[static_cast<std::size_t>(index)] != -1) {
                continue;
            }

            distance[static_cast<std::size_t>(index)] =
                distance[static_cast<std::size_t>(maze.index(current))] + 1;
            queue.push(next);
        }
    }

    return -1;
}

void testKnownCsesStyleMaze() {
    std::istringstream input(
        "5 8\n"
        "########\n"
        "#.A#...#\n"
        "#.##.#B#\n"
        "#......#\n"
        "########\n"
    );

    const Maze maze = Maze::fromCses(input);
    const BfsTrace trace = LabyrinthSolver::solve(maze);

    require(trace.found, "Known maze should have a path.");
    require(trace.pathMoves.size() == 9, "Known maze shortest path length should be 9.");
    validatePath(maze, trace.pathMoves);
}

void testUniqueCorridor() {
    const Maze maze = Maze::fromLines({
        "#######",
        "#A...B#",
        "#######"
    });

    const BfsTrace trace = LabyrinthSolver::solve(maze);
    require(trace.found, "Corridor should have a path.");
    require(trace.pathMoves == "RRRR", "Corridor path should be exactly RRRR.");
    require(trace.pathCells.size() == 5, "Path cells should include both endpoints.");
}

void testNoPath() {
    const Maze maze = Maze::fromLines({
        "#####",
        "#A#B#",
        "#####"
    });

    const BfsTrace trace = LabyrinthSolver::solve(maze);
    require(!trace.found, "Blocked maze should not have a path.");
    require(trace.pathMoves.empty(), "No-path result should have no moves.");
    require(!trace.snapshots.empty(), "No-path trace should still contain snapshots.");
    require(trace.snapshots.back().finished, "Final no-path snapshot must be finished.");
    require(!trace.snapshots.back().found, "Final no-path snapshot must report failure.");
}

void testRandomMazesAgainstIndependentBfs() {
    for (unsigned int seed = 0; seed < 100; ++seed) {
        const Maze maze = Maze::randomMaze(20, 30, seed);
        const BfsTrace trace = LabyrinthSolver::solve(maze);
        const int expectedDistance = independentShortestDistance(maze);

        require(expectedDistance >= 0, "Generated maze should always be solvable.");
        require(trace.found, "Solver failed on a guaranteed-solvable generated maze.");
        require(
            static_cast<int>(trace.pathMoves.size()) == expectedDistance,
            "Solver path was not shortest on generated maze."
        );
        validatePath(maze, trace.pathMoves);
    }
}

void testTraceShape() {
    const Maze maze = Maze::sampleOne();
    const BfsTrace trace = LabyrinthSolver::solve(maze);
    const std::size_t expectedStateCount =
        static_cast<std::size_t>(maze.rows() * maze.cols());

    require(!trace.snapshots.empty(), "Trace must contain at least one snapshot.");
    require(trace.snapshots.front().queueSize == 1, "Initial queue should contain A.");
    require(trace.snapshots.back().finished, "Last snapshot must be marked finished.");
    require(trace.snapshots.back().found == trace.found, "Final snapshot result mismatch.");
    require(trace.snapshots.back().queueSize == 0, "Final snapshot queue must be empty.");

    for (const BfsSnapshot& snapshot : trace.snapshots) {
        require(snapshot.states.size() == expectedStateCount, "Snapshot state size mismatch.");
    }
}


void testMazeEditingAndRoundTrip() {
    Maze maze(10, 12);
    maze.setWall({3, 3}, true);
    maze.setStart({2, 2});
    maze.setTarget({7, 9});

    require(maze.isWall({3, 3}), "Edited wall should be present.");
    require(maze.isPassable(maze.start()), "Edited start must be passable.");
    require(maze.isPassable(maze.target()), "Edited target must be passable.");

    const Maze reconstructed = Maze::fromLines(maze.toCsesLines());
    require(reconstructed.start() == maze.start(), "Round-trip start mismatch.");
    require(reconstructed.target() == maze.target(), "Round-trip target mismatch.");
    require(reconstructed.isWall({3, 3}), "Round-trip wall mismatch.");

    maze.clearWalls();
    require(!maze.isWall({3, 3}), "Clear walls should open internal cells.");
    require(maze.isWall({0, 0}), "Clear walls should preserve the outer border.");
}

void testTraceInvariants() {
    const Maze maze = Maze::sampleOne();
    const BfsTrace trace = LabyrinthSolver::solve(maze);

    require(trace.found, "Sample one should be solvable.");
    require(
        trace.pathCells.size() == trace.pathMoves.size() + 1,
        "Path cell count must equal move count plus one."
    );
    require(trace.pathCells.front() == maze.start(), "Path must start at A.");
    require(trace.pathCells.back() == maze.target(), "Path must end at B.");

    int previousExplored = -1;
    for (const BfsSnapshot& snapshot : trace.snapshots) {
        require(
            snapshot.exploredCount >= previousExplored,
            "Explored count must never decrease."
        );
        previousExplored = snapshot.exploredCount;
    }

    const BfsSnapshot& finalSnapshot = trace.snapshots.back();
    for (Cell cell : trace.pathCells) {
        require(
            finalSnapshot.states[static_cast<std::size_t>(maze.index(cell))] == CellState::Path,
            "Every reconstructed path cell must be marked as Path."
        );
    }
}

void testInvalidInputRejected() {
    bool threw = false;

    try {
        (void)Maze::fromLines({
            "#####",
            "#A..#",
            "#####"
        });
    } catch (const std::invalid_argument&) {
        threw = true;
    }

    require(threw, "Maze without B should be rejected.");
}
}

int main() {
    try {
        testKnownCsesStyleMaze();
        testUniqueCorridor();
        testNoPath();
        testRandomMazesAgainstIndependentBfs();
        testTraceShape();
        testMazeEditingAndRoundTrip();
        testTraceInvariants();
        testInvalidInputRejected();
        std::cout << "All labyrinth solver tests passed.\n";
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
