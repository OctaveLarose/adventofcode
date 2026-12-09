cmake_minimum_required(VERSION 4.4)
project(aoc2026)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Z3 CONFIG REQUIRED)

add_executable(aoc2026 src/day07.cpp)
target_link_libraries(aoc2026 PRIVATE z3::libz3)