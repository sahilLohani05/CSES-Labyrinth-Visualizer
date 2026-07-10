#include "LabyrinthSolver.hpp"
#include "Maze.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        const Maze maze = Maze::fromCses(std::cin);
        const BfsTrace trace = LabyrinthSolver::solve(maze);

        if (!trace.found) {
            std::cout << "NO\n";
            return 0;
        }

        std::cout << "YES\n";
        std::cout << trace.pathMoves.size() << '\n';
        std::cout << trace.pathMoves << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Input error: " << error.what() << '\n';
        return 1;
    }
}
