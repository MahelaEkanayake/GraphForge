# Stage 01 — C++ Fundamentals

**Status: Completed — Lessons 01–09 have been implemented, compiled, and run.**

This stage establishes the language foundations needed before class design,
resource-management patterns, and the STL are studied in depth.

## Completed lessons

| Lesson | Directory | Topics |
|---|---|---|
| 01 | [`01_types_and_aliases/`](01_types_and_aliases/README.md) | Fundamental and fixed-width types, variables, signed/unsigned integers, aliases, pairs, `sizeof`, numeric limits |
| 02 | [`02_operators_and_expressions/`](02_operators_and_expressions/README.md) | Arithmetic, assignment, comparison, logical, bitwise, shifts, increments, precedence, unsigned overflow |
| 03 | [`03_conditions_and_loops/`](03_conditions_and_loops/README.md) | Conditional statements, `switch`, loops, range-based `for`, `break`, `continue` |
| 04 | [`04_functions/`](04_functions/README.md) | Declarations, definitions, return values, parameters, pass by value, overloading, recursion |
| 05 | [`05_references_and_pointers/`](05_references_and_pointers/README.md) | Addresses, references, pointers, dereferencing, null pointers, parameter passing |
| 06 | [`06_const_correctness/`](06_const_correctness/README.md) | Const objects, references, pointer constness, read-only interfaces |
| 07 | [`07_arrays_and_strings/`](07_arrays_and_strings/README.md) | C-style arrays, `std::array`, introductory `std::vector`, strings, `std::string_view` |
| 08 | [`08_scope_and_lifetime/`](08_scope_and_lifetime/README.md) | Scope, automatic/static storage duration, object lifetime, return by value |
| 09 | [`09_stack_and_heap/`](09_stack_and_heap/README.md) | Automatic/dynamic storage, `new`/`delete`, dynamic arrays, `std::vector`, introductory `std::unique_ptr` |

## Stage boundary

- **Classes and objects are taught in Stage 02** (`02_object_oriented_programming/`).
  They are intentionally not included in this stage.
- Stage 01 introduces stack/heap terminology and demonstrates manual allocation
  and `std::unique_ptr`. Stage 03 revisits resource management in depth, with
  RAII, ownership models, exception safety, and smart-pointer design.
- `std::vector`, `std::array`, and `std::string_view` are introduced here;
  Stage 04 studies the STL comprehensively.

## Build convention

From an individual lesson directory, compile into its ignored `build/` folder:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

The experiment sources and lesson notes are part of the GitHub repository.
Generated executables and build directories are not.

See the [complete curriculum](../../docs/LEARNING_PATH.md).
