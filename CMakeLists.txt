cmake_minimum_required(VERSION 3.16)
project(Puzzle8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Descarga raylib automáticamente desde GitHub
include(FetchContent)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Tipo de compilación" FORCE)
endif()

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

add_executable(puzzle8
    src/main.cpp
    src/Board.cpp
    src/Button.cpp
    src/Heuristic.cpp
    src/AlgorithmAstar.cpp
    src/MenuManager.cpp
    src/ViewBoard.cpp
    src/ViewSmart.cpp
    src/CaptureNames.cpp
    src/Scores.cpp
    src/ViewScores.cpp)

target_include_directories(puzzle8 PRIVATE include)
target_link_libraries(puzzle8 PRIVATE raylib)