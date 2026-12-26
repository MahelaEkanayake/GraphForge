# Lesson 08 — Scope and Object Lifetime

**Status: Completed.**

## Concepts demonstrated

- Namespace and block scope.
- Automatic local variables and static local variables.
- Static storage duration for a namespace-scope object.
- Return by value rather than returning a reference to a local object.
- A local `std::vector` and its scope-bound cleanup.

## GraphForge connection

References, pointers, and views are safe only while the referenced object
remains alive. Understanding lifetime is essential before designing graph
views, task ownership, and concurrent access.

## Build and run

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/lifetime_experiment
./build/lifetime_experiment
```
