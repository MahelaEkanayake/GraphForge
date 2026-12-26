# Lesson 03 — Conditions and Loops

**Status: Completed.**

## Concepts demonstrated

- `if`, `else if`, and `else`.
- `switch` and `break`.
- `for`, `while`, `do-while`, and range-based `for`.
- `break` and `continue`.
- A fixed-size visited-state array using `std::array<bool, N>`.

## GraphForge connection

Graph traversal repeatedly checks conditions and iterates through vertices and
neighbours. The visited-state example previews a common BFS requirement.

## Build and run

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/control_flow_experiment
./build/control_flow_experiment
```
