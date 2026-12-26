# Lesson 01 — Types and Type Aliases

**Status: Completed.**

## Concepts demonstrated

- Fundamental types: `int`, `float`, `double`, `char`, and `bool`.
- Fixed-width integers from `<cstdint>`: `std::int32_t`, `std::uint32_t`, and `std::uint64_t`.
- Signed and unsigned values and their numeric limits.
- Type aliases using `using`, including `Vertex` and `Edge`.
- `std::pair` and `sizeof`.

## GraphForge connection

A 32-bit unsigned vertex identifier is compact and cannot represent negative
IDs. The actual supported vertex-count contract must still be enforced by the
Graph implementation. `sizeof(Edge)` and the sizes of fundamental types are
platform/implementation observations, not universal assumptions.

## Build and run

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/types_experiment
./build/types_experiment
```
