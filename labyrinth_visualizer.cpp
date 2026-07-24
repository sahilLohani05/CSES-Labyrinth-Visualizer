#include <SFML/Graphics.hpp>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

const int INF = 1'000'000'000;

struct Position
{
    int row;
    int column;
};

enum class VisualizationPhase
{
    Search,
    Complete
};

bool samePosition(const Position& first, const Position& second)
{
    return first.row == second.row &&
           first.column == second.column;
}

// ---------------------------------------------------------
// BFS from A to B
// ---------------------------------------------------------

bool runLabyrinthBFS(
    const vector<string>& grid,
    const Position& startPosition,
    const Position& endPosition,
    vector<vector<int>>& distanceTime,
    vector<vector<char>>& parentMove,
    vector<Position>& visitOrder
)
{
    int rows = static_cast<int>(grid.size());
    int columns = static_cast<int>(grid[0].size());

    distanceTime.assign(
        rows,
        vector<int>(columns, INF)
    );

    parentMove.assign(
        rows,
        vector<char>(columns, '?')
    );

    visitOrder.clear();

    queue<Position> bfsQueue;

    bfsQueue.push(startPosition);
    distanceTime[startPosition.row][startPosition.column] = 0;
    visitOrder.push_back(startPosition);

    const int rowChange[4] = {-1, 0, 1, 0};
    const int columnChange[4] = {0, -1, 0, 1};
    const char moveCharacter[4] = {'U', 'L', 'D', 'R'};

    while (!bfsQueue.empty())
    {
        Position current = bfsQueue.front();
        bfsQueue.pop();

        if (samePosition(current, endPosition))
        {
            return true;
        }

        for (int direction = 0; direction < 4; direction++)
        {
            int nextRow =
                current.row + rowChange[direction];

            int nextColumn =
                current.column + columnChange[direction];

            if (
                nextRow < 0 ||
                nextRow >= rows ||
                nextColumn < 0 ||
                nextColumn >= columns
            )
            {
                continue;
            }

            if (grid[nextRow][nextColumn] == '#')
            {
                continue;
            }

            if (distanceTime[nextRow][nextColumn] != INF)
            {
                continue;
            }

            distanceTime[nextRow][nextColumn] =
                distanceTime[current.row][current.column] + 1;

            parentMove[nextRow][nextColumn] =
                moveCharacter[direction];

            Position nextPosition{
                nextRow,
                nextColumn
            };

            bfsQueue.push(nextPosition);
            visitOrder.push_back(nextPosition);
        }
    }

    return false;
}

// ---------------------------------------------------------
// Reconstruct shortest path from A to B
// ---------------------------------------------------------

vector<Position> reconstructPath(
    const Position& startPosition,
    const Position& endPosition,
    const vector<vector<char>>& parentMove,
    string& pathString
)
{
    vector<Position> finalPath;
    pathString.clear();

    Position current = endPosition;
    finalPath.push_back(current);

    while (!samePosition(current, startPosition))
    {
        char move =
            parentMove[current.row][current.column];

        if (move == '?')
        {
            pathString.clear();
            return {};
        }

        pathString.push_back(move);

        if (move == 'U')
        {
            current.row++;
        }
        else if (move == 'D')
        {
            current.row--;
        }
        else if (move == 'L')
        {
            current.column++;
        }
        else if (move == 'R')
        {
            current.column--;
        }

        finalPath.push_back(current);
    }

    reverse(pathString.begin(), pathString.end());
    reverse(finalPath.begin(), finalPath.end());

    return finalPath;
}

// ---------------------------------------------------------
// Largest finite BFS distance
// ---------------------------------------------------------

int findMaximumTime(
    const vector<vector<int>>& distanceTime
)
{
    int maximumTime = 0;

    for (const vector<int>& row : distanceTime)
    {
        for (int time : row)
        {
            if (time != INF)
            {
                maximumTime = max(maximumTime, time);
            }
        }
    }

    return maximumTime;
}

int main()
{
    // -------------------------------------------------
    // 1. Load maze.txt
    // -------------------------------------------------

    ifstream inputFile("maze.txt");

    if (!inputFile.is_open())
    {
        cerr << "Error: Could not open maze.txt\n";
        cerr << "Place maze.txt in the same folder as the executable.\n";
        return 1;
    }

    vector<string> grid;
    string line;

    while (getline(inputFile, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (!line.empty())
        {
            grid.push_back(line);
        }
    }

    inputFile.close();

    if (grid.empty())
    {
        cerr << "Error: maze.txt is empty\n";
        return 1;
    }

    // -------------------------------------------------
    // 2. Validate grid
    // -------------------------------------------------

    const int rows =
        static_cast<int>(grid.size());

    const int columns =
        static_cast<int>(grid[0].size());

    const int cellSize = 60;

    Position startPosition{-1, -1};
    Position endPosition{-1, -1};

    int startCount = 0;
    int endCount = 0;

    for (int row = 0; row < rows; row++)
    {
        if (static_cast<int>(grid[row].size()) != columns)
        {
            cerr << "Error: All maze rows must have equal length\n";
            return 1;
        }

        for (int column = 0; column < columns; column++)
        {
            char currentCell = grid[row][column];

            if (
                currentCell != '#' &&
                currentCell != '.' &&
                currentCell != 'A' &&
                currentCell != 'B'
            )
            {
                cerr << "Error: Invalid character '"
                     << currentCell
                     << "' at ("
                     << row << ", "
                     << column << ")\n";

                cerr << "Allowed characters: # . A B\n";
                return 1;
            }

            if (currentCell == 'A')
            {
                startPosition = {row, column};
                startCount++;
            }
            else if (currentCell == 'B')
            {
                endPosition = {row, column};
                endCount++;
            }
        }
    }

    if (startCount != 1 || endCount != 1)
    {
        cerr << "Error: Maze must contain exactly one A and one B\n";
        return 1;
    }

    // -------------------------------------------------
    // 3. Run BFS
    // -------------------------------------------------

    vector<vector<int>> distanceTime;
    vector<vector<char>> parentMove;
    vector<Position> visitOrder;

    bool reachedDestination = runLabyrinthBFS(
        grid,
        startPosition,
        endPosition,
        distanceTime,
        parentMove,
        visitOrder
    );

    int maxSearchTime =
        reachedDestination
            ? distanceTime[endPosition.row][endPosition.column]
            : findMaximumTime(distanceTime);

    // -------------------------------------------------
    // 4. Reconstruct path
    // -------------------------------------------------

    string pathString;
    vector<Position> finalPath;

    if (reachedDestination)
    {
        finalPath = reconstructPath(
            startPosition,
            endPosition,
            parentMove,
            pathString
        );
    }

    vector<vector<bool>> isFinalPath(
        rows,
        vector<bool>(columns, false)
    );

    for (const Position& position : finalPath)
    {
        isFinalPath[position.row][position.column] = true;
    }

    // -------------------------------------------------
    // 5. Terminal information
    // -------------------------------------------------

    cout << "Start position: ("
         << startPosition.row << ", "
         << startPosition.column << ")\n";

    cout << "Destination position: ("
         << endPosition.row << ", "
         << endPosition.column << ")\n";

    cout << "Cells discovered by BFS: "
         << visitOrder.size() << '\n';

    cout << "\nResult: ";

    if (reachedDestination)
    {
        cout << "DESTINATION REACHABLE\n";

        cout << "Shortest distance: "
             << distanceTime[endPosition.row][endPosition.column]
             << '\n';

        cout << "Path: "
             << pathString
             << '\n';
    }
    else
    {
        cout << "DESTINATION UNREACHABLE\n";
    }

    cout << "\nControls:\n";
    cout << "N      - Next BFS layer or final phase\n";
    cout << "R      - Reset visualization\n";
    cout << "Escape - Close\n\n";

    cout << "Phase: BFS exploration\n";
    cout << "BFS step: 0\n";

    // -------------------------------------------------
    // 6. Create SFML window
    // -------------------------------------------------

    sf::RenderWindow window(
        sf::VideoMode(
            columns * cellSize,
            rows * cellSize
        ),
        "LabyrinthSolver - BFS Exploration"
    );

    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    VisualizationPhase phase =
        VisualizationPhase::Search;

    int currentSearchStep = 0;

    sf::RectangleShape cell;

    cell.setSize(
        sf::Vector2f(
            static_cast<float>(cellSize - 2),
            static_cast<float>(cellSize - 2)
        )
    );

    // -------------------------------------------------
    // 7. Main visualization loop
    // -------------------------------------------------

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Escape)
                {
                    window.close();
                }
                else if (event.key.code == sf::Keyboard::R)
                {
                    phase = VisualizationPhase::Search;
                    currentSearchStep = 0;

                    window.setTitle(
                        "LabyrinthSolver - BFS Exploration"
                    );

                    cout << "\nVisualization reset\n";
                    cout << "Phase: BFS exploration\n";
                    cout << "BFS step: 0\n";
                }
                else if (event.key.code == sf::Keyboard::N)
                {
                    if (phase == VisualizationPhase::Search)
                    {
                        if (currentSearchStep < maxSearchTime)
                        {
                            currentSearchStep++;

                            cout << "BFS step: "
                                 << currentSearchStep
                                 << '\n';
                        }
                        else
                        {
                            phase = VisualizationPhase::Complete;

                            if (reachedDestination)
                            {
                                window.setTitle(
                                    "LabyrinthSolver - PATH FOUND"
                                );

                                cout << "\nBFS exploration complete\n";
                                cout << "Result: PATH FOUND\n";
                                cout << "Shortest distance: "
                                     << pathString.size()
                                     << '\n';
                                cout << "Path: "
                                     << pathString
                                     << '\n';
                            }
                            else
                            {
                                window.setTitle(
                                    "LabyrinthSolver - UNREACHABLE"
                                );

                                cout << "\nBFS exploration complete\n";
                                cout << "Result: UNREACHABLE\n";
                            }
                        }
                    }
                    else
                    {
                        cout << "Visualization already complete\n";
                    }
                }
            }
        }

        // -------------------------------------------------
        // Drawing
        // -------------------------------------------------

        window.clear(
            sf::Color(25, 25, 25)
        );

        for (int row = 0; row < rows; row++)
        {
            for (int column = 0;
                 column < columns;
                 column++)
            {
                char currentCell =
                    grid[row][column];

                if (currentCell == '#')
                {
                    cell.setFillColor(
                        sf::Color(50, 50, 50)
                    );
                }
                else if (currentCell == 'A')
                {
                    cell.setFillColor(
                        sf::Color::Green
                    );
                }
                else if (currentCell == 'B')
                {
                    cell.setFillColor(
                        sf::Color::Red
                    );
                }
                else if (
                    phase == VisualizationPhase::Complete &&
                    reachedDestination &&
                    isFinalPath[row][column]
                )
                {
                    cell.setFillColor(
                        sf::Color(255, 215, 0)
                    );
                }
                else if (
                    distanceTime[row][column] != INF &&
                    distanceTime[row][column] <= currentSearchStep
                )
                {
                    if (
                        distanceTime[row][column] ==
                        currentSearchStep
                    )
                    {
                        cell.setFillColor(
                            sf::Color(80, 200, 255)
                        );
                    }
                    else
                    {
                        cell.setFillColor(
                            sf::Color(70, 130, 255)
                        );
                    }
                }
                else
                {
                    cell.setFillColor(
                        sf::Color(210, 210, 210)
                    );
                }

                float x =
                    static_cast<float>(
                        column * cellSize
                    );

                float y =
                    static_cast<float>(
                        row * cellSize
                    );

                cell.setPosition(x, y);
                window.draw(cell);
            }
        }

        window.display();
    }

    return 0;
}
