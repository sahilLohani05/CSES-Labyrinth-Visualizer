#include "Visualizer.hpp"

#include "PixelFont.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
const sf::Color Background{15, 19, 27};
const sf::Color Panel{25, 31, 43};
const sf::Color PanelBorder{55, 66, 84};
const sf::Color TextPrimary{232, 238, 247};
const sf::Color TextMuted{160, 174, 194};
const sf::Color Accent{70, 145, 240};
const sf::Color Success{72, 205, 125};
const sf::Color Danger{232, 82, 92};
const sf::Color Warning{245, 180, 65};

std::string shortenMessage(const std::string& message, std::size_t limit) {
    if (message.size() <= limit) {
        return message;
    }

    if (limit <= 3) {
        return message.substr(0, limit);
    }

    return message.substr(0, limit - 3) + "...";
}
}

Visualizer::Visualizer()
    : window_(sf::VideoMode({WindowWidth, WindowHeight}), "CSES Labyrinth BFS Visualizer"),
      maze_(Maze::sampleOne()),
      message_("READY - PRESS SPACE OR CLICK PLAY") {
    window_.setFramerateLimit(60);
    window_.setKeyRepeatEnabled(false);
    updateButtonLayout();
    rebuildTrace();
}

void Visualizer::run() {
    while (window_.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Visualizer::processEvents() {
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
            continue;
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            handleKey(keyPressed->code);
            continue;
        }

        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            handleMouse(*mousePressed);
        }
    }
}

void Visualizer::handleKey(sf::Keyboard::Key key) {
    using Key = sf::Keyboard::Key;

    if (key == Key::Escape) {
        window_.close();
    } else if (key == Key::Space) {
        togglePlayPause();
    } else if (key == Key::N || key == Key::Right) {
        stepForward();
    } else if (key == Key::P || key == Key::Left) {
        stepBack();
    } else if (key == Key::R) {
        resetAnimation();
    } else if (key == Key::G) {
        loadRandom();
    } else if (key == Key::C) {
        clearMaze();
    } else if (key == Key::Num1) {
        loadSampleOne();
    } else if (key == Key::Num2) {
        loadSampleTwo();
    } else if (key == Key::L) {
        loadFromFile();
    } else if (key == Key::Up) {
        delayMilliseconds_ = std::max(10, delayMilliseconds_ - 10);
        message_ = "SPEED INCREASED";
    } else if (key == Key::Down) {
        delayMilliseconds_ = std::min(400, delayMilliseconds_ + 10);
        message_ = "SPEED DECREASED";
    }
}

void Visualizer::handleMouse(const sf::Event::MouseButtonPressed& event) {
    const sf::Vector2f mousePosition{
        static_cast<float>(event.position.x),
        static_cast<float>(event.position.y)
    };

    if (event.button == sf::Mouse::Button::Left) {
        for (const Button& button : buttons_) {
            if (button.bounds.contains(mousePosition)) {
                performButtonAction(button.action);
                return;
            }
        }
    }

    if (running_) {
        message_ = "PAUSE BEFORE EDITING THE GRID";
        return;
    }

    const Cell cell = mouseToCell(event.position);
    if (!maze_.inBounds(cell)) {
        return;
    }

    try {
        if (event.button == sf::Mouse::Button::Right) {
            maze_.setWall(cell, false);
            message_ = "CELL ERASED";
        } else if (event.button == sf::Mouse::Button::Left) {
            const bool shiftHeld =
                sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);
            const bool controlHeld =
                sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RControl);

            if (shiftHeld) {
                maze_.setStart(cell);
                message_ = "START A MOVED";
            } else if (controlHeld) {
                maze_.setTarget(cell);
                message_ = "TARGET B MOVED";
            } else {
                maze_.toggleWall(cell);
                message_ = "WALL TOGGLED";
            }
        } else {
            return;
        }

        rebuildTrace();
    } catch (const std::exception& error) {
        message_ = shortenMessage(error.what(), 42);
    }
}

void Visualizer::update() {
    if (!running_ || trace_.snapshots.empty()) {
        return;
    }

    if (animationClock_.getElapsedTime().asMilliseconds() < delayMilliseconds_) {
        return;
    }

    animationClock_.restart();

    if (snapshotIndex_ + 1 < trace_.snapshots.size()) {
        ++snapshotIndex_;
    }

    if (currentSnapshot().finished) {
        running_ = false;
        message_ = currentSnapshot().found
            ? "SHORTEST PATH FOUND"
            : "NO PATH EXISTS";
    }
}

void Visualizer::render() {
    window_.clear(Background);
    drawHeader();
    drawGrid();
    drawSidePanel();
    drawButtons();
    window_.display();
}

void Visualizer::rebuildTrace(bool keepAtStart) {
    trace_ = LabyrinthSolver::solve(maze_);
    running_ = false;

    if (keepAtStart || snapshotIndex_ >= trace_.snapshots.size()) {
        snapshotIndex_ = 0;
    }
}

void Visualizer::togglePlayPause() {
    if (trace_.snapshots.empty()) {
        rebuildTrace();
    }

    if (currentSnapshot().finished) {
        snapshotIndex_ = 0;
    }

    running_ = !running_;
    animationClock_.restart();
    message_ = running_ ? "BFS RUNNING" : "BFS PAUSED";
}

void Visualizer::stepForward() {
    running_ = false;

    if (snapshotIndex_ + 1 < trace_.snapshots.size()) {
        ++snapshotIndex_;
        message_ = "MOVED ONE BFS STEP FORWARD";
    } else {
        message_ = "ALREADY AT FINAL STEP";
    }
}

void Visualizer::stepBack() {
    running_ = false;

    if (snapshotIndex_ > 0) {
        --snapshotIndex_;
        message_ = "MOVED ONE BFS STEP BACK";
    } else {
        message_ = "ALREADY AT FIRST STEP";
    }
}

void Visualizer::resetAnimation() {
    running_ = false;
    snapshotIndex_ = 0;
    message_ = "ANIMATION RESET";
}

void Visualizer::loadSampleOne() {
    maze_ = Maze::sampleOne();
    message_ = "LOADED SOLVABLE SAMPLE";
    rebuildTrace();
}

void Visualizer::loadSampleTwo() {
    maze_ = Maze::sampleTwo();
    message_ = "LOADED NO PATH SAMPLE";
    rebuildTrace();
}

void Visualizer::loadRandom() {
    maze_ = Maze::randomMaze(20, 30, ++randomSeed_);
    message_ = "GENERATED RANDOM SOLVABLE MAZE";
    rebuildTrace();
}

void Visualizer::loadFromFile() {
    const std::array<std::string, 4> candidates{
        "data/labyrinth.txt",
        "../data/labyrinth.txt",
        "../../data/labyrinth.txt",
        "../../../data/labyrinth.txt"
    };

    for (const std::string& path : candidates) {
        std::ifstream input(path);
        if (!input) {
            continue;
        }

        try {
            maze_ = Maze::fromCses(input);
            message_ = "LOADED DATA LABYRINTH TXT";
            rebuildTrace();
            return;
        } catch (const std::exception& error) {
            message_ = shortenMessage(error.what(), 42);
            return;
        }
    }

    message_ = "COULD NOT FIND DATA LABYRINTH TXT";
}

void Visualizer::clearMaze() {
    maze_.clearWalls();
    message_ = "CLEARED INTERNAL WALLS";
    rebuildTrace();
}

const BfsSnapshot& Visualizer::currentSnapshot() const {
    if (trace_.snapshots.empty()) {
        throw std::logic_error("BFS trace has no snapshots.");
    }

    return trace_.snapshots.at(snapshotIndex_);
}

Visualizer::Status Visualizer::status() const {
    const BfsSnapshot& snapshot = currentSnapshot();

    if (running_) {
        return Status::Running;
    }

    if (snapshot.finished) {
        return snapshot.found ? Status::Found : Status::NoPath;
    }

    if (snapshotIndex_ > 0) {
        return Status::Paused;
    }

    return Status::Ready;
}

Visualizer::GridLayout Visualizer::gridLayout() const {
    constexpr float availableWidth = 850.0f;
    constexpr float availableHeight = 700.0f;
    constexpr float left = 20.0f;
    constexpr float top = 70.0f;

    const float widthCell = availableWidth / static_cast<float>(maze_.cols());
    const float heightCell = availableHeight / static_cast<float>(maze_.rows());
    const float cellSize = std::floor(std::min(widthCell, heightCell));
    const sf::Vector2f size{
        cellSize * static_cast<float>(maze_.cols()),
        cellSize * static_cast<float>(maze_.rows())
    };
    const sf::Vector2f origin{
        left + (availableWidth - size.x) / 2.0f,
        top + (availableHeight - size.y) / 2.0f
    };

    return {cellSize, origin, size};
}

Cell Visualizer::mouseToCell(sf::Vector2i mouse) const {
    const GridLayout layout = gridLayout();
    const float localX = static_cast<float>(mouse.x) - layout.origin.x;
    const float localY = static_cast<float>(mouse.y) - layout.origin.y;

    if (localX < 0.0f || localY < 0.0f ||
        localX >= layout.size.x || localY >= layout.size.y) {
        return {-1, -1};
    }

    return {
        static_cast<int>(localY / layout.cellSize),
        static_cast<int>(localX / layout.cellSize)
    };
}

void Visualizer::drawHeader() {
    PixelFont::draw(
        window_,
        "CSES LABYRINTH - BFS SHORTEST PATH VISUALIZER",
        {24.0f, 20.0f},
        3.0f,
        TextPrimary
    );

    const std::string rightText = "STATUS: " + statusText();
    const sf::Vector2f size = PixelFont::measure(rightText, 2.0f);
    PixelFont::draw(
        window_,
        rightText,
        {static_cast<float>(WindowWidth) - size.x - 24.0f, 26.0f},
        2.0f,
        status() == Status::Found ? Success :
        status() == Status::NoPath ? Danger :
        status() == Status::Running ? Accent : Warning
    );
}

void Visualizer::drawGrid() {
    const GridLayout layout = gridLayout();
    const BfsSnapshot& snapshot = currentSnapshot();
    const float gap = std::max(1.0f, layout.cellSize * 0.06f);

    for (int row = 0; row < maze_.rows(); ++row) {
        for (int col = 0; col < maze_.cols(); ++col) {
            const Cell cell{row, col};
            const int index = maze_.index(cell);
            const CellState state = snapshot.states.at(static_cast<std::size_t>(index));

            sf::RectangleShape rectangle({
                layout.cellSize - gap,
                layout.cellSize - gap
            });
            rectangle.setPosition({
                layout.origin.x + static_cast<float>(col) * layout.cellSize + gap / 2.0f,
                layout.origin.y + static_cast<float>(row) * layout.cellSize + gap / 2.0f
            });
            rectangle.setFillColor(cellColor(cell, state));
            window_.draw(rectangle);

            if (cell == snapshot.current && !snapshot.finished) {
                sf::RectangleShape outline({layout.cellSize - gap, layout.cellSize - gap});
                outline.setPosition(rectangle.getPosition());
                outline.setFillColor(sf::Color::Transparent);
                outline.setOutlineThickness(-std::max(1.0f, layout.cellSize * 0.08f));
                outline.setOutlineColor(sf::Color{255, 244, 180});
                window_.draw(outline);
            }
        }
    }

    const float labelScale = std::max(1.0f, std::floor(layout.cellSize / 9.0f));
    for (const auto& [cell, label] : std::array<std::pair<Cell, std::string>, 2>{
             std::pair<Cell, std::string>{maze_.start(), "A"},
             std::pair<Cell, std::string>{maze_.target(), "B"}}) {
        const sf::Vector2f labelSize = PixelFont::measure(label, labelScale);
        const sf::Vector2f labelPosition{
            layout.origin.x + static_cast<float>(cell.col) * layout.cellSize +
                (layout.cellSize - labelSize.x) / 2.0f,
            layout.origin.y + static_cast<float>(cell.row) * layout.cellSize +
                (layout.cellSize - labelSize.y) / 2.0f
        };
        PixelFont::draw(window_, label, labelPosition, labelScale, sf::Color::White);
    }
}

void Visualizer::drawSidePanel() {
    sf::RectangleShape panel({360.0f, 720.0f});
    panel.setPosition({900.0f, 60.0f});
    panel.setFillColor(Panel);
    panel.setOutlineThickness(1.0f);
    panel.setOutlineColor(PanelBorder);
    window_.draw(panel);

    const BfsSnapshot& snapshot = currentSnapshot();
    const float x = 920.0f;

    PixelFont::draw(window_, "BFS STATE", {x, 78.0f}, 2.5f, TextPrimary);
    PixelFont::draw(window_, "STATUS: " + statusText(), {x, 112.0f}, 1.7f, Accent);
    PixelFont::draw(
        window_,
        "STEP: " + std::to_string(snapshotIndex_ + 1) + " / " +
            std::to_string(trace_.snapshots.size()),
        {x, 140.0f},
        1.6f,
        TextMuted
    );
    PixelFont::draw(
        window_,
        "EXPLORED: " + std::to_string(snapshot.exploredCount),
        {x, 166.0f},
        1.6f,
        TextMuted
    );
    PixelFont::draw(
        window_,
        "QUEUE SIZE: " + std::to_string(snapshot.queueSize),
        {x, 192.0f},
        1.6f,
        TextMuted
    );
    PixelFont::draw(
        window_,
        "DELAY: " + std::to_string(delayMilliseconds_) + " MS",
        {x, 218.0f},
        1.6f,
        TextMuted
    );
    PixelFont::draw(
        window_,
        "DISTANCE: " + (trace_.found ? std::to_string(trace_.pathMoves.size()) : std::string("-")),
        {x, 244.0f},
        1.6f,
        TextMuted
    );

    PixelFont::draw(window_, "PATH MOVES", {x, 278.0f}, 1.8f, TextPrimary);
    PixelFont::draw(window_, wrappedPath(24), {x, 306.0f}, 1.4f, Success);

    drawLegend(x, 382.0f);

    PixelFont::draw(window_, "CONTROLS", {x, 475.0f}, 1.8f, TextPrimary);
    PixelFont::draw(
        window_,
        "SPACE PLAY PAUSE\nN RIGHT NEXT   P LEFT BACK\nR RESET   G RANDOM\n1 PATH SAMPLE   2 NO PATH\nL LOAD FILE   C CLEAR\nUP DOWN CHANGE SPEED\nLEFT CLICK TOGGLE WALL\nRIGHT CLICK ERASE WALL\nSHIFT CLICK SET A\nCTRL CLICK SET B",
        {x, 503.0f},
        1.1f,
        TextMuted,
        1.0f,
        2.0f
    );

    PixelFont::draw(
        window_,
        shortenMessage(message_, 46),
        {x, 607.0f},
        1.15f,
        Warning
    );
}

void Visualizer::drawButtons() {
    const sf::Vector2i mouse = sf::Mouse::getPosition(window_);
    const sf::Vector2f mousePosition{
        static_cast<float>(mouse.x),
        static_cast<float>(mouse.y)
    };

    for (const Button& button : buttons_) {
        drawButton(button, button.bounds.contains(mousePosition));
    }
}

void Visualizer::drawLegend(float x, float y) {
    struct LegendItem {
        sf::Color color;
        const char* label;
    };

    const std::array<LegendItem, 4> items{{
        {Accent, "FRONTIER"},
        {sf::Color{132, 100, 210}, "PROCESSED"},
        {Success, "SHORTEST PATH"},
        {sf::Color{43, 50, 63}, "WALL"}
    }};

    PixelFont::draw(window_, "LEGEND", {x, y}, 1.8f, TextPrimary);

    for (std::size_t index = 0; index < items.size(); ++index) {
        const float itemY = y + 28.0f + static_cast<float>(index) * 22.0f;
        sf::RectangleShape swatch({14.0f, 14.0f});
        swatch.setPosition({x, itemY});
        swatch.setFillColor(items[index].color);
        window_.draw(swatch);
        PixelFont::draw(
            window_,
            items[index].label,
            {x + 24.0f, itemY + 1.0f},
            1.25f,
            TextMuted
        );
    }
}

void Visualizer::drawButton(const Button& button, bool hovered) {
    sf::RectangleShape rectangle(button.bounds.size);
    rectangle.setPosition(button.bounds.position);
    rectangle.setFillColor(hovered ? sf::Color{58, 76, 104} : sf::Color{42, 53, 72});
    rectangle.setOutlineThickness(1.0f);
    rectangle.setOutlineColor(hovered ? Accent : PanelBorder);
    window_.draw(rectangle);

    std::string label = button.label;
    if (button.action == ButtonAction::PlayPause && running_) {
        label = "PAUSE";
    }

    const float scale = 1.35f;
    const sf::Vector2f size = PixelFont::measure(label, scale);
    PixelFont::draw(
        window_,
        label,
        {
            button.bounds.position.x + (button.bounds.size.x - size.x) / 2.0f,
            button.bounds.position.y + (button.bounds.size.y - size.y) / 2.0f
        },
        scale,
        TextPrimary
    );
}

sf::Color Visualizer::cellColor(Cell cell, CellState state) const {
    if (maze_.isWall(cell)) {
        return {43, 50, 63};
    }

    if (cell == maze_.start()) {
        return {35, 160, 95};
    }

    if (cell == maze_.target()) {
        return {205, 66, 78};
    }

    if (cell == currentSnapshot().current && !currentSnapshot().finished) {
        return {245, 155, 55};
    }

    switch (state) {
        case CellState::Frontier:
            return Accent;
        case CellState::Processed:
            return {132, 100, 210};
        case CellState::Path:
            return Success;
        case CellState::Unseen:
        default:
            return {225, 231, 240};
    }
}

std::string Visualizer::statusText() const {
    switch (status()) {
        case Status::Ready:
            return "READY";
        case Status::Running:
            return "RUNNING";
        case Status::Paused:
            return "PAUSED";
        case Status::Found:
            return "FOUND";
        case Status::NoPath:
            return "NO PATH";
    }

    return "UNKNOWN";
}

std::string Visualizer::wrappedPath(std::size_t width) const {
    if (!trace_.found) {
        return currentSnapshot().finished ? "NO PATH" : "-";
    }

    if (trace_.pathMoves.empty()) {
        return "EMPTY";
    }

    constexpr std::size_t maximumDisplayedMoves = 96;
    const std::string displayed = trace_.pathMoves.substr(0, maximumDisplayedMoves);
    std::string result;

    for (std::size_t index = 0; index < displayed.size(); ++index) {
        if (index > 0 && index % width == 0) {
            result.push_back('\n');
        }
        result.push_back(displayed[index]);
    }

    if (trace_.pathMoves.size() > maximumDisplayedMoves) {
        result += "...";
    }

    return result;
}

void Visualizer::performButtonAction(ButtonAction action) {
    switch (action) {
        case ButtonAction::PlayPause:
            togglePlayPause();
            break;
        case ButtonAction::StepForward:
            stepForward();
            break;
        case ButtonAction::StepBack:
            stepBack();
            break;
        case ButtonAction::Reset:
            resetAnimation();
            break;
        case ButtonAction::Random:
            loadRandom();
            break;
        case ButtonAction::Clear:
            clearMaze();
            break;
    }
}

void Visualizer::updateButtonLayout() {
    constexpr float left = 920.0f;
    constexpr float right = 1088.0f;
    constexpr float width = 148.0f;
    constexpr float height = 36.0f;
    constexpr float firstY = 634.0f;
    constexpr float rowGap = 45.0f;

    buttons_ = {
        {{{left, firstY}, {width, height}}, "PLAY", ButtonAction::PlayPause},
        {{{right, firstY}, {width, height}}, "STEP", ButtonAction::StepForward},
        {{{left, firstY + rowGap}, {width, height}}, "BACK", ButtonAction::StepBack},
        {{{right, firstY + rowGap}, {width, height}}, "RESET", ButtonAction::Reset},
        {{{left, firstY + 2.0f * rowGap}, {width, height}}, "RANDOM", ButtonAction::Random},
        {{{right, firstY + 2.0f * rowGap}, {width, height}}, "CLEAR", ButtonAction::Clear}
    };
}
