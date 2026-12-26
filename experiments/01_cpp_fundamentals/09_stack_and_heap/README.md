# Lesson 09 — Stack and Heap (Introductory)

**Status: Completed.**

## Concepts demonstrated

- Automatic storage and the common stack implementation model.
- Dynamic allocation with `new` and matching release with `delete`.
- Dynamic arrays with `new[]` and matching release with `delete[]`.
- Automatic resource cleanup provided by `std::vector`.
- Introductory `std::unique_ptr` and ownership transfer with `std::move`.

## Important distinction

C++ specifies storage durations and object lifetimes; stack and heap are common
implementation models. The raw `new`/`delete` examples are for learning only.
Prefer standard-library containers and RAII-managed ownership in application
code. Stage 03 revisits RAII, smart pointers, exception safety, and ownership
in much greater depth.

## GraphForge connection

CSR offsets and destinations will be owned by `std::vector`, which manages its
allocation and releases it when the vector's lifetime ends.

## Build and run

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/memory_experiment
./build/memory_experiment
```
