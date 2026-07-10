#pragma once

#include "LabyrinthSolver.hpp"
#include "Maze.hpp"

#include <SFML/Graphics.hpp>

#include <array>
#include <string>
#include <vector>

class Visualizer {
public:
    Visualizer();
    void run();

private:
    enum class Status {
        Ready,
        Running,
        Paused,
        Found,
        NoPath
    };

    struct GridLayout {
        float cellSize{0.0f};
        sf::Vector2f origin{};
        sf::Vector2f size{};
    };

    enum class ButtonAction {
        PlayPause,
        StepForward,
        StepBack,
        Reset,
        Random,
        Clear
    };

    struct Button {
        sf::FloatRect bounds;
        std::string label;
        ButtonAction action;
    };

    static constexpr unsigned int WindowWidth = 1280;
    static constexpr unsigned int WindowHeight = 800;

    sf::RenderWindow window_;
    Maze maze_;
    BfsTrace trace_;
    std::size_t snapshotIndex_{0};
    bool running_{false};
    int delayMilliseconds_{65};
    unsigned int randomSeed_{1337};
    sf::Clock animationClock_;
    std::string message_;
    std::vector<Button> buttons_;

    void processEvents();
    void handleKey(sf::Keyboard::Key key);
    void handleMouse(const sf::Event::MouseButtonPressed& event);
    void update();
    void render();

    void rebuildTrace(bool keepAtStart = true);
    void togglePlayPause();
    void stepForward();
    void stepBack();
    void resetAnimation();
    void loadSampleOne();
    void loadSampleTwo();
    void loadRandom();
    void loadFromFile();
    void clearMaze();

    [[nodiscard]] const BfsSnapshot& currentSnapshot() const;
    [[nodiscard]] Status status() const;
    [[nodiscard]] GridLayout gridLayout() const;
    [[nodiscard]] Cell mouseToCell(sf::Vector2i mouse) const;

    void drawHeader();
    void drawGrid();
    void drawSidePanel();
    void drawButtons();
    void drawLegend(float x, float y);
    void drawButton(const Button& button, bool hovered);

    [[nodiscard]] sf::Color cellColor(Cell cell, CellState state) const;
    [[nodiscard]] std::string statusText() const;
    [[nodiscard]] std::string wrappedPath(std::size_t width) const;

    void performButtonAction(ButtonAction action);
    void updateButtonLayout();
};
