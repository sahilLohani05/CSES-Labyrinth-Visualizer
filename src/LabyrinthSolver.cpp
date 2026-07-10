#include "LabyrinthSolver.hpp"

#include <algorithm>
#include <array>
#include <queue>
#include <stdexcept>

BfsTrace LabyrinthSolver::solve(const Maze& maze) {
    const int totalCells = maze.rows() * maze.cols();
    const Cell start = maze.start();
    const Cell target = maze.target();

    if (!maze.isPassable(start) || !maze.isPassable(target)) {
        throw std::logic_error("Start and target must be passable cells.");
    }

    BfsTrace trace;
    std::vector<CellState> states(static_cast<std::size_t>(totalCells), CellState::Unseen);
    std::vector<bool> visited(static_cast<std::size_t>(totalCells), false);
    std::vector<Cell> parent(static_cast<std::size_t>(totalCells), Cell{-1, -1});
    std::vector<char> moveFromParent(static_cast<std::size_t>(totalCells), '\0');
    std::queue<Cell> queue;

    const auto addSnapshot = [&](Cell current, int explored, bool finished, bool found) {
        trace.snapshots.push_back({
            states,
            current,
            queue.size(),
            explored,
            finished,
            found
        });
    };

    const int startIndex = maze.index(start);
    visited[static_cast<std::size_t>(startIndex)] = true;
    states[static_cast<std::size_t>(startIndex)] = CellState::Frontier;
    queue.push(start);

    int exploredCount = 0;
    addSnapshot(start, exploredCount, false, false);

    constexpr std::array<int, 4> rowDelta{1, 0, -1, 0};
    constexpr std::array<int, 4> colDelta{0, 1, 0, -1};
    constexpr std::array<char, 4> moveLetter{'D', 'R', 'U', 'L'};

    bool found = false;
    Cell lastCurrent = start;

    while (!queue.empty()) {
        const Cell current = queue.front();
        queue.pop();
        lastCurrent = current;

        const int currentIndex = maze.index(current);
        states[static_cast<std::size_t>(currentIndex)] = CellState::Processed;
        ++exploredCount;
        addSnapshot(current, exploredCount, false, false);

        if (current == target) {
            found = true;
            break;
        }

        for (std::size_t direction = 0; direction < rowDelta.size(); ++direction) {
            const Cell next{
                current.row + rowDelta[direction],
                current.col + colDelta[direction]
            };

            if (!maze.inBounds(next) || !maze.isPassable(next)) {
                continue;
            }

            const int nextIndex = maze.index(next);
            if (visited[static_cast<std::size_t>(nextIndex)]) {
                continue;
            }

            visited[static_cast<std::size_t>(nextIndex)] = true;
            parent[static_cast<std::size_t>(nextIndex)] = current;
            moveFromParent[static_cast<std::size_t>(nextIndex)] = moveLetter[direction];
            states[static_cast<std::size_t>(nextIndex)] = CellState::Frontier;
            queue.push(next);
            addSnapshot(current, exploredCount, false, false);
        }
    }

    trace.found = found;

    if (found) {
        while (!queue.empty()) {
            queue.pop();
        }
        std::vector<Cell> reversedCells;
        std::string reversedMoves;
        Cell cursor = target;
        reversedCells.push_back(cursor);

        while (cursor != start) {
            const int cursorIndex = maze.index(cursor);
            const char move = moveFromParent[static_cast<std::size_t>(cursorIndex)];
            const Cell previous = parent[static_cast<std::size_t>(cursorIndex)];

            if (move == '\0' || previous.row < 0 || previous.col < 0) {
                throw std::logic_error("BFS parent chain is incomplete.");
            }

            reversedMoves.push_back(move);
            cursor = previous;
            reversedCells.push_back(cursor);
        }

        std::reverse(reversedCells.begin(), reversedCells.end());
        std::reverse(reversedMoves.begin(), reversedMoves.end());

        trace.pathCells = reversedCells;
        trace.pathMoves = reversedMoves;

        for (Cell cell : trace.pathCells) {
            states[static_cast<std::size_t>(maze.index(cell))] = CellState::Path;
            lastCurrent = cell;
            addSnapshot(cell, exploredCount, false, true);
        }
    }

    addSnapshot(lastCurrent, exploredCount, true, found);
    return trace;
}
