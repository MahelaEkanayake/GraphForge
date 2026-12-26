# Lesson 06 — Const Correctness

**Status: Completed.**

## Concepts demonstrated

- Const objects and const references.
- Pointer to const: `const T*`.
- Const pointer: `T* const`.
- Const pointer to const: `const T* const`.
- Read-only function parameters and array access.

## GraphForge connection

Graph algorithms should be able to inspect graph topology without mutating it.
Const references and const member functions communicate that intent in the
public API.

## Build and run

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/const_experiment
./build/const_experiment
```
