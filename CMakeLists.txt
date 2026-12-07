cmake_minimum_required(VERSION 3.14)
project(DroneSwarm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(swarm_core STATIC
    src/ArmorDecorator.cpp src/AttackerDrone.cpp src/Battery.cpp
    src/DefenderDrone.cpp   src/Drone.cpp        src/GPS.cpp
    src/Map.cpp             src/Render.cpp       src/ScoutDrone.cpp
    src/Wall.cpp)

target_include_directories(swarm_core PUBLIC include third_party)
target_compile_options(swarm_core PRIVATE -Wall)

add_executable(simulator src/main.cpp)
target_link_libraries(simulator PRIVATE swarm_core)

include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(unit_tests tests/test_swarm.cpp)
target_link_libraries(unit_tests PRIVATE swarm_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(unit_tests)
