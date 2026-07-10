#include "Visualizer.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        Visualizer visualizer;
        visualizer.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << '\n';
        return 1;
    }
}
