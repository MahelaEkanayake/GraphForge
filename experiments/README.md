# C++ Learning Experiments

This directory contains focused, standalone experiments used to learn the C++
language, standard library, compilation model, memory management, and
concurrency concepts needed by GraphForge. The source files and notes are
intentional repository content and should be committed to GitHub.

Do not add a blanket ignore rule for `experiments/`. The root `.gitignore`
excludes local `build/` directories and generated compiler outputs while
keeping experiment source code and Markdown documentation visible.

## Learning stages

| Directory | Focus | Current status |
|---|---|---|
| `00_environment/` | Compiler pipeline, linking, symbols, ODR, CMake | Initial experiment set completed |
| `01_cpp_fundamentals/` | Types, operators, control flow, functions, pointers, const, arrays, strings, scope, lifetime, introductory allocation | **Lessons 01–09 completed** |
| `02_object_oriented_programming/` | Classes, object lifetime, encapsulation, composition, inheritance, polymorphism, interfaces, SOLID | **Lessons 01–12 completed** |
| `03_memory_management/` | Object lifetime, RAII, dynamic allocation, smart pointers, ownership, copy/move semantics, Rule of Zero/Three/Five | **Lessons 01–10 completed** |
| `04_stl/` | Containers, iterators, algorithms, complexity, memory behaviour, utilities, hashing, allocators/PMR | **Lessons 01–15 completed** |
| `05_lambdas/` | Closures, capture modes, callable objects, STL algorithms, lifetime, performance | **Lessons 01–12 completed** |
| `06_templates/` | Function/class templates, deduction, variadic templates, forwarding, type traits, Concepts, compile-time programming | **Lessons 01–12 completed** |
| `07_move_semantics/` | Value categories, move operations, `noexcept`, move iterators, perfect forwarding, RAII | **Lessons 01–12 completed** |
| `08_multithreading/` | Thread lifecycle and worker execution | Planned |
| `09_synchronization/` | Mutexes, locks, condition variables | Planned |
| `10_atomic_operations/` | Atomics, compare-and-swap, memory ordering | Planned |
| `11_futures_promises/` | Asynchronous execution and result propagation | Planned |
| `12_parallel_programming/` | Scheduling, partitioning, parallel algorithms | Planned |
| `13_performance/` | Profiling, benchmarking, cache and memory behaviour | Planned |
| `14_design_patterns/` | Reusable design and execution patterns | Planned |

Stage 04 includes 15 standalone experiments, from sequence and associative
containers through iterators, algorithms, memory behaviour, custom hashing,
and PMR. Its stage guide records the lesson index and observed benchmark
results: [Stage 04 — STL](04_stl/README.md).

Stage 05 includes 12 standalone experiments covering lambda syntax and closure
objects, capture and ownership semantics, generic and compile-time lambdas,
STL algorithm integration, lifetime safety, callable abstractions, and
performance observations. Its stage guide records the lesson index,
GraphForge application notes, and measured results:
[Stage 05 — Lambdas and Callable Objects](05_lambdas/README.md).

Stage 06 includes 12 standalone experiments covering function and class
templates, deduction, specialisation, variadic templates, fold expressions,
perfect forwarding, type traits, C++20 Concepts, and compile-time programming.
Its final experiment integrates the techniques in a small GraphForge-style
component; it is not the production CSR engine. The stage guide records the
lesson map, build commands, and design limitations:
[Stage 06 — Templates and Generic Programming](06_templates/README.md).

Stage 07 includes 12 experiments covering value categories, move constructors
and assignment, `noexcept`, moved-from invariants, move-only types, copy elision,
move iterators, perfect forwarding, smart-pointer ownership, custom deleters,
and RAII resource wrappers. Its final integration demonstrates move-aware task
creation and single-threaded queue transfer; it is not a production concurrent
executor. Run `experiments/07_move_semantics/verify_all.sh` from the repository
root (or `./verify_all.sh` from the stage directory) to compile and execute all
12 Stage 07 experiments with warnings treated as errors. See
[Stage 07 — Advanced Move Semantics and Resource Management]
(07_move_semantics/README.md) for the lesson map and design notes.

See [the full learning path](../docs/LEARNING_PATH.md).

## Build-output convention

Keep generated files out of source directories. From an individual experiment
directory, use:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

For a CMake experiment:

```bash
cmake -S . -B build
cmake --build build -j"$(nproc)"
```

All nested `build/` directories are ignored by Git. Source files, headers,
README files, and useful learning notes remain tracked.

For sanitizer experiments, use the documented sanitizer flags and keep the
intentionally faulty demonstration programs separate from normal experiments.
For example, Stage 03's `leak_demo.cpp` intentionally leaks memory and is
compiled separately with AddressSanitizer/LeakSanitizer.

## Learning workflow

Understand the concept, demonstrate it in a focused experiment, inspect the
result, and then apply it to GraphForge when the implementation needs it. Keep
experiments small enough that the behaviour being studied is clear.

Stage-level READMEs are the source of truth for lesson order, experiment names,
build commands, and stage completion status. The curriculum overview is
maintained in [the learning path](../docs/LEARNING_PATH.md).
