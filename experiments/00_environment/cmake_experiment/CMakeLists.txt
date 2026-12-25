cmake_minimum_required(VERSION 3.20)

project(CMakeExperiment VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Reusable library
add_library(mathlib
    src/math.cpp
)

target_include_directories(mathlib
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

# Main executable
add_executable(cmake_experiment
    src/main.cpp
)

target_link_libraries(cmake_experiment
    PRIVATE
    mathlib
)