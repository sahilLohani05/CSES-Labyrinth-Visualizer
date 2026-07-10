cmake_minimum_required(VERSION 3.28)

project(CSESLabyrinthVisualizer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin)

option(LABYRINTH_BUILD_VISUALIZER "Build the SFML visualizer" ON)
option(LABYRINTH_BUILD_TESTS "Build automated solver tests" ON)

add_library(labyrinth_core
    src/Maze.cpp
    src/LabyrinthSolver.cpp
)

target_include_directories(labyrinth_core PUBLIC include)
target_compile_features(labyrinth_core PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(labyrinth_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(labyrinth_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(labyrinth_cli src/cli_main.cpp)
target_link_libraries(labyrinth_cli PRIVATE labyrinth_core)
target_compile_features(labyrinth_cli PRIVATE cxx_std_17)

if(LABYRINTH_BUILD_VISUALIZER)
    include(FetchContent)

    # Build SFML using the same compiler as this project. This prevents the
    # compiler/library ABI mismatch that often occurs with prebuilt MinGW SDKs.
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    if(MINGW)
        set(SFML_USE_STATIC_STD_LIBS ON CACHE BOOL "" FORCE)
    endif()
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
    )

    FetchContent_MakeAvailable(SFML)

    add_executable(LabyrinthVisualizer
        src/main.cpp
        src/Visualizer.cpp
        src/PixelFont.cpp
    )

    target_link_libraries(
        LabyrinthVisualizer
        PRIVATE
        labyrinth_core
        SFML::Graphics
    )

    target_include_directories(LabyrinthVisualizer PRIVATE include)
    target_compile_features(LabyrinthVisualizer PRIVATE cxx_std_17)

    if(MSVC)
        target_compile_options(LabyrinthVisualizer PRIVATE /W4 /permissive-)
    else()
        target_compile_options(LabyrinthVisualizer PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    if(MINGW)
        # Avoid loading C++ runtime DLLs from an unrelated MinGW installation.
        target_link_options(
            LabyrinthVisualizer
            PRIVATE
            -static-libgcc
            -static-libstdc++
        )
    endif()

    add_custom_command(
        TARGET LabyrinthVisualizer
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_CURRENT_SOURCE_DIR}/data
                $<TARGET_FILE_DIR:LabyrinthVisualizer>/data
        COMMENT "Copying sample labyrinth data"
    )

    set_property(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        PROPERTY VS_STARTUP_PROJECT LabyrinthVisualizer
    )
endif()

if(LABYRINTH_BUILD_TESTS)
    enable_testing()

    add_executable(labyrinth_tests tests/test_solver.cpp)
    target_link_libraries(labyrinth_tests PRIVATE labyrinth_core)
    target_compile_features(labyrinth_tests PRIVATE cxx_std_17)

    add_test(NAME labyrinth_solver_tests COMMAND labyrinth_tests)
endif()
