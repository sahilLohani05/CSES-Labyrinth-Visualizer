#include "Maze.hpp"

#include <algorithm>
#include <istream>
#include <random>
#include <stdexcept>

namespace {
constexpr int MinRows = 3;
constexpr int MinCols = 3;
constexpr int MaxRows = 40;
constexpr int MaxCols = 60;
}

Maze::Maze(int rows, int cols)
    : rows_(rows),
      cols_(cols),
      grid_(static_cast<std::size_t>(rows), std::string(static_cast<std::size_t>(cols), '.')),
      start_{1, 1},
      target_{rows - 2, cols - 2} {
    validateDimensions(rows, cols);

    for (int row = 0; row < rows_; ++row) {
        grid_[row][0] = '#';
        grid_[row][cols_ - 1] = '#';
    }

    for (int col = 0; col < cols_; ++col) {
        grid_[0][col] = '#';
        grid_[rows_ - 1][col] = '#';
    }
}

Maze Maze::fromCses(std::istream& input) {
    int rows = 0;
    int cols = 0;

    if (!(input >> rows >> cols)) {
        throw std::runtime_error("Could not read labyrinth dimensions.");
    }

    validateDimensions(rows, cols);

    std::vector<std::string> lines(static_cast<std::size_t>(rows));
    for (std::string& line : lines) {
        if (!(input >> line)) {
            throw std::runtime_error("Could not read every labyrinth row.");
        }
    }

    return fromLines(lines);
}

Maze Maze::fromLines(const std::vector<std::string>& lines) {
    if (lines.empty()) {
        throw std::invalid_argument("The labyrinth cannot be empty.");
    }

    const int rows = static_cast<int>(lines.size());
    const int cols = static_cast<int>(lines.front().size());
    validateDimensions(rows, cols);

    Maze maze(rows, cols);
    maze.grid_ = lines;

    int startCount = 0;
    int targetCount = 0;

    for (int row = 0; row < rows; ++row) {
        if (static_cast<int>(maze.grid_[row].size()) != cols) {
            throw std::invalid_argument("Every labyrinth row must have equal length.");
        }

        for (int col = 0; col < cols; ++col) {
            char& cell = maze.grid_[row][col];

            if (cell == 'A') {
                maze.start_ = {row, col};
                cell = '.';
                ++startCount;
            } else if (cell == 'B') {
                maze.target_ = {row, col};
                cell = '.';
                ++targetCount;
            } else if (cell != '.' && cell != '#') {
                throw std::invalid_argument("Labyrinth cells must be '.', '#', 'A', or 'B'.");
            }
        }
    }

    if (startCount != 1 || targetCount != 1) {
        throw std::invalid_argument("The labyrinth must contain exactly one A and one B.");
    }

    return maze;
}

Maze Maze::sampleOne() {
    return randomMaze(20, 30, 20260710U);
}

Maze Maze::sampleTwo() {
    Maze maze = randomMaze(20, 30, 9001U);
    const Cell target = maze.target();

    const std::vector<Cell> neighbours{
        {target.row - 1, target.col},
        {target.row + 1, target.col},
        {target.row, target.col - 1},
        {target.row, target.col + 1}
    };

    for (Cell cell : neighbours) {
        if (maze.inBounds(cell) && cell != maze.start() && cell != maze.target()) {
            maze.setWall(cell, true);
        }
    }

    return maze;
}

Maze Maze::randomMaze(int rows, int cols, unsigned int seed) {
    Maze maze(rows, cols);
    std::mt19937 randomEngine(seed);
    std::bernoulli_distribution makeWall(0.29);

    for (int row = 1; row < rows - 1; ++row) {
        for (int col = 1; col < cols - 1; ++col) {
            const Cell cell{row, col};
            if (cell != maze.start_ && cell != maze.target_) {
                maze.grid_[row][col] = makeWall(randomEngine) ? '#' : '.';
            }
        }
    }

    // Carve a guaranteed route so the random example always demonstrates
    // successful BFS and path reconstruction.
    Cell cursor = maze.start_;
    maze.grid_[cursor.row][cursor.col] = '.';

    while (cursor.col < maze.target_.col) {
        ++cursor.col;
        maze.grid_[cursor.row][cursor.col] = '.';
    }

    while (cursor.row < maze.target_.row) {
        ++cursor.row;
        maze.grid_[cursor.row][cursor.col] = '.';
    }

    return maze;
}

int Maze::rows() const noexcept {
    return rows_;
}

int Maze::cols() const noexcept {
    return cols_;
}

bool Maze::inBounds(Cell cell) const noexcept {
    return cell.row >= 0 && cell.row < rows_ && cell.col >= 0 && cell.col < cols_;
}

bool Maze::isWall(Cell cell) const {
    validateCell(cell);
    return grid_[cell.row][cell.col] == '#';
}

bool Maze::isPassable(Cell cell) const {
    return inBounds(cell) && !isWall(cell);
}

Cell Maze::start() const noexcept {
    return start_;
}

Cell Maze::target() const noexcept {
    return target_;
}

int Maze::index(Cell cell) const {
    validateCell(cell);
    return cell.row * cols_ + cell.col;
}

std::vector<std::string> Maze::toCsesLines() const {
    std::vector<std::string> result = grid_;
    result[start_.row][start_.col] = 'A';
    result[target_.row][target_.col] = 'B';
    return result;
}

void Maze::setWall(Cell cell, bool wall) {
    validateCell(cell);

    if (cell == start_ || cell == target_) {
        return;
    }

    grid_[cell.row][cell.col] = wall ? '#' : '.';
}

void Maze::toggleWall(Cell cell) {
    validateCell(cell);

    if (cell == start_ || cell == target_) {
        return;
    }

    grid_[cell.row][cell.col] = grid_[cell.row][cell.col] == '#' ? '.' : '#';
}

void Maze::setStart(Cell cell) {
    validateCell(cell);

    if (cell == target_) {
        return;
    }

    grid_[cell.row][cell.col] = '.';
    start_ = cell;
}

void Maze::setTarget(Cell cell) {
    validateCell(cell);

    if (cell == start_) {
        return;
    }

    grid_[cell.row][cell.col] = '.';
    target_ = cell;
}

void Maze::clearWalls() {
    std::fill(grid_.begin(), grid_.end(), std::string(static_cast<std::size_t>(cols_), '.'));

    for (int row = 0; row < rows_; ++row) {
        grid_[row][0] = '#';
        grid_[row][cols_ - 1] = '#';
    }

    for (int col = 0; col < cols_; ++col) {
        grid_[0][col] = '#';
        grid_[rows_ - 1][col] = '#';
    }

    grid_[start_.row][start_.col] = '.';
    grid_[target_.row][target_.col] = '.';
}

void Maze::validateDimensions(int rows, int cols) {
    if (rows < MinRows || cols < MinCols || rows > MaxRows || cols > MaxCols) {
        throw std::invalid_argument("Visualizer dimensions must be between 3x3 and 40x60.");
    }
}

void Maze::validateCell(Cell cell) const {
    if (!inBounds(cell)) {
        throw std::out_of_range("Cell is outside the labyrinth.");
    }
}
