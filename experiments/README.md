# C++ Learning Experiments

This directory contains small, standalone experiments used to learn the C++
language, standard library, compilation model, memory management, and
concurrency concepts needed by GraphForge.

These are intentional source-code learning materials and should be committed
to GitHub. **Do not add a blanket ignore rule for `experiments/`.** The root
`.gitignore` excludes generated build directories and known compiler outputs,
not the experiment source code or Markdown notes.

## Learning stages

| Directory | Focus |
|---|---|
| `00_environment/` | Compiler pipeline, linking, symbols, ODR, CMake |
| `01_cpp_fundamentals/` | Types, functions, references, pointers, const correctness |
| `02_object_oriented_programming/` | Classes, objects, encapsulation, constructors, polymorphism |
| `03_memory_management/` | Lifetime, RAII, ownership, smart pointers |
| `04_stl/` | Containers, iterators, algorithms, complexity |
| `05_lambdas/` | Closures, capture modes, callbacks |
| `06_templates/` | Generic programming, templates, concepts |
| `07_move_semantics/` | Copy/move operations and efficient resource transfer |
| `08_multithreading/` | Thread lifecycle and worker execution |
| `09_synchronization/` | Mutexes, locks, condition variables |
| `10_atomic_operations/` | Atomics, compare-and-swap, memory ordering |
| `11_futures_promises/` | Asynchronous execution and result propagation |
| `12_parallel_programming/` | Scheduling, partitioning, parallel algorithms |
| `13_performance/` | Profiling, benchmarking, cache and memory behaviour |
| `14_design_patterns/` | Reusable design and execution patterns |

See [the full learning path](../docs/LEARNING_PATH.md).

## Build-output convention

Keep generated files out of the source directories. For a standalone experiment,
use a local `build/` directory:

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
README files, and other useful learning notes remain tracked.
