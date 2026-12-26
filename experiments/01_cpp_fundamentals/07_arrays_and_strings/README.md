# Lesson 07 — Arrays and Strings

**Status: Completed.**

## Concepts demonstrated

- C-style fixed-size arrays and indexing.
- `std::array` and its `.size()` / `.at()` interface.
- Introductory `std::vector`, including `size()` and `capacity()`.
- Null-terminated C-style strings.
- `std::string` ownership and modification.
- Non-owning `std::string_view`.

## GraphForge connection

The graph's CSR arrays and algorithm workspaces will use contiguous standard
containers. This experiment introduces the containers; Stage 04 studies the
STL more systematically. A view such as `std::string_view` must not outlive its
underlying character storage.

## Build and run

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/arrays_experiment
./build/arrays_experiment
```
