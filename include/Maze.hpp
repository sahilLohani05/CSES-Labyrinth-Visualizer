#pragma once

#include <iosfwd>
#include <string>
#include <vector>

struct Cell {
    int row{-1};
    int col{-1};

    friend bool operator==(const Cell& lhs, const Cell& rhs) {
        return lhs.row == rhs.row && lhs.col == rhs.col;
    }

    friend bool operator!=(const Cell& lhs, const Cell& rhs) {
        return !(lhs == rhs);
    }
};

class Maze {
public:
    Maze(int rows = 20, int cols = 30);

    static Maze fromCses(std::istream& input);
    static Maze fromLines(const std::vector<std::string>& lines);
    static Maze sampleOne();
    static Maze sampleTwo();
    static Maze randomMaze(int rows, int cols, unsigned int seed);

    [[nodiscard]] int rows() const noexcept;
    [[nodiscard]] int cols() const noexcept;
    [[nodiscard]] bool inBounds(Cell cell) const noexcept;
    [[nodiscard]] bool isWall(Cell cell) const;
    [[nodiscard]] bool isPassable(Cell cell) const;
    [[nodiscard]] Cell start() const noexcept;
    [[nodiscard]] Cell target() const noexcept;
    [[nodiscard]] int index(Cell cell) const;
    [[nodiscard]] std::vector<std::string> toCsesLines() const;

    void setWall(Cell cell, bool wall);
    void toggleWall(Cell cell);
    void setStart(Cell cell);
    void setTarget(Cell cell);
    void clearWalls();

private:
    int rows_{};
    int cols_{};
    std::vector<std::string> grid_;
    Cell start_{};
    Cell target_{};

    static void validateDimensions(int rows, int cols);
    void validateCell(Cell cell) const;
};
