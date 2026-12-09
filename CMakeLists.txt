cmake_minimum_required(VERSION 3.16)
project(SiAKOD_PZ10 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bellman knapsack/bellman.cpp)
add_executable(greedy knapsack/greedy.cpp)
add_executable(brute_force knapsack/brute_force.cpp)
