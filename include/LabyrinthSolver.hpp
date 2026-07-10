#pragma once

#include "Maze.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

enum class CellState : std::uint8_t {
    Unseen = 0,
    Frontier = 1,
    Processed = 2,
    Path = 3
};

struct BfsSnapshot {
    std::vector<CellState> states;
    Cell current{-1, -1};
    std::size_t queueSize{0};
    int exploredCount{0};
    bool finished{false};
    bool found{false};
};

struct BfsTrace {
    std::vector<BfsSnapshot> snapshots;
    bool found{false};
    std::string pathMoves;
    std::vector<Cell> pathCells;
};

class LabyrinthSolver {
public:
    static BfsTrace solve(const Maze& maze);
};
