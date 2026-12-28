# GraphForge

**A high-performance parallel graph-processing engine built with modern C++20.**

GraphForge is an educational systems-programming project focused on the design,
implementation, correctness, and performance measurement of graph-processing
algorithms on multicore CPUs. The intended progression is to build a compact
sequential engine first, then introduce parallel execution and measured
optimisations.

> **Current status:** The environment/build experiments and Stages 01–07 of the
> C++ learning curriculum are complete. Stage 07 adds 12 advanced move-semantics
> experiments covering value categories, move construction/assignment,
> `noexcept`, moved-from invariants, move-only types, copy elision, move iterators,
> perfect forwarding, RAII, and resource ownership. Its final experiment
> integrates move-aware tasks, queue transfer, snapshots, and an RAII audit log
> in a standalone GraphForge-style demonstration. Stages 06–07 are learning
> components; neither is the production CSR graph engine.
> The initial `Graph` interface declaration exists in
> `include/graphforge/graph.hpp`, but the production CSR implementation, graph
> algorithms, root build, automated tests, and benchmark executable are not yet
> complete.

## Project goals

- Build a reusable graph-processing library in C++20.
- Use a memory-efficient Compressed Sparse Row (CSR) representation.
- Implement and test sequential Breadth-First Search (BFS) and PageRank.
- Add parallel execution, beginning with a reusable thread pool and suitable
  task-partitioning strategies.
- Compare sequential and parallel implementations using repeatable benchmarks.
- Study memory layout, cache locality, synchronisation costs, and scalability.
- Keep correctness tests, design decisions, and performance results documented.

GraphForge is a CPU parallel-processing project. It provides experience in
systems-level C++ and parallel algorithms; it is not itself a GPU or FPGA
implementation.

## Planned technology

| Area | Planned technology |
|---|---|
| Language | C++20 |
| Build system | CMake |
| Graph storage | CSR using contiguous `std::vector` storage |
| Algorithms | BFS and PageRank |
| Parallel execution | C++ standard threading facilities |
| Testing | Automated unit and correctness tests |
| Performance | Repeatable benchmarks and profiling |

The specific test framework and benchmark framework will be selected during
implementation rather than assumed in advance.

## Repository layout

```text
GraphForge/
├── include/graphforge/       # Public library headers
├── src/                      # Library implementation
├── app/                      # Command-line application
├── tests/                    # Correctness and regression tests
├── benchmarks/               # Performance benchmarks
├── data/                     # Small sample graph inputs
├── docs/
│   ├── LEARNING_PATH.md      # C++ learning curriculum and progress
│   ├── PROJECT_PLAN.md       # Engineering milestones and status
│   └── design/               # Architecture and data-structure notes
└── experiments/              # Standalone C++ learning experiments
    ├── 00_environment/
    ├── 01_cpp_fundamentals/
    ├── 02_object_oriented_programming/
    ├── 03_memory_management/
    ├── 04_stl/
    ├── 05_lambdas/
    ├── 06_templates/
    ├── 07_move_semantics/
    ├── 08_multithreading/
    ├── 09_synchronization/
    ├── 10_atomic_operations/
    ├── 11_futures_promises/
    ├── 12_parallel_programming/
    ├── 13_performance/
    └── 14_design_patterns/
```

The `experiments/` directory is intentional project content and should be
committed to GitHub. Source files and Markdown notes are tracked; generated
executables and build outputs are excluded by `.gitignore`.

## Learning workflow

The repository has two connected tracks:

1. **Learning laboratory — `experiments/`:** small, isolated programs used to
   understand one C++ concept or systems behaviour at a time.
2. **GraphForge engine — repository root:** reusable code that applies those
   concepts to graph storage, algorithms, parallel execution, and performance.

The intended cycle is:

**Learn a concept → run a focused experiment → apply it in GraphForge → test
correctness → measure performance.**

See [the C++ learning path](docs/LEARNING_PATH.md) and
[the engineering plan](docs/PROJECT_PLAN.md).

## Current learning progress

| Stage | Focus | Status |
|---|---|---|
| 00 | Environment and build fundamentals | Initial experiment set completed |
| 01 | C++ fundamentals | **Completed — Lessons 01–09** |
| 02 | Object-oriented programming | **Completed — Lessons 01–12** |
| 03 | Memory management and resource ownership | **Completed — Lessons 01–10** |
| 04 | Standard Template Library (STL) | **Completed — Lessons 01–15** |
| 05 | Lambdas and callable objects | **Completed — Lessons 01–12** |
| 06 | Templates and generic programming | **Completed — Lessons 01–12** |
| 07 | Advanced move semantics and perfect forwarding | **Completed — Lessons 01–12** |
| 08–12 | Multithreading and parallel programming | Planned |
| 13–14 | Performance engineering and design patterns | Planned |

Stage 02 covers classes, constructors/destructors, encapsulation, object
relationships, inheritance, runtime polymorphism, abstract interfaces, virtual
destructors, and SOLID principles. Its experiment index is in
[`experiments/02_object_oriented_programming/README.md`](experiments/02_object_oriented_programming/README.md).

Stage 03 covers object lifetime, RAII, manual dynamic allocation, leak detection,
smart-pointer ownership, borrowing, copy semantics, move semantics, and the
Rule of Zero/Three/Five. See
[`experiments/03_memory_management/README.md`](experiments/03_memory_management/README.md).

Stage 04 covers 15 STL experiments, including sequence and associative
containers, iterators, algorithms, container adaptors, memory behaviour, modern
utilities, custom comparators and hashing, and allocators/PMR. The experiments
include measured container-selection and allocation comparisons. See
[`experiments/04_stl/README.md`](experiments/04_stl/README.md) for the lesson
index, results, and GraphForge design implications. In particular,
`std::vector`, contiguous storage, and complexity analysis will inform the CSR
graph representation.

Stage 05 covers 12 lambda and callable-object experiments, from closure and
capture semantics through generic/compile-time lambdas, STL algorithm
integration, lifetime safety, `std::function`, and performance measurement.
The final experiment is a standalone sequential adjacency-list analysis; it is
not the production CSR engine. See
[`experiments/05_lambdas/README.md`](experiments/05_lambdas/README.md) for the
lesson index, observed measurements, and design guidance.

Stage 06 covers 12 template and generic-programming experiments, including
function/class templates, deduction, specialisation, parameter packs, fold
expressions, perfect forwarding, type traits, C++20 Concepts, and compile-time
programming. The final experiment combines constrained metric storage, graph
node insertion, generic invocation, event logging, and compile-time node-index
generation. It remains a learning component rather than the production graph
engine. See
[`experiments/06_templates/README.md`](experiments/06_templates/README.md) for
the lesson index, build commands, and design limitations.

Stage 07 covers 12 advanced move-semantics and resource-management experiments,
including value categories, move construction and assignment, `noexcept`,
moved-from invariants, move-only types, copy elision, move iterators, perfect
forwarding, smart pointers, weak ownership, custom deleters, and RAII file
handling. Its final integration demonstrates move-aware task creation, task
queue ownership transfer, snapshot creation, and RAII audit logging. The queue
is a single-threaded learning demonstration, not a production concurrent task
executor. See
[`experiments/07_move_semantics/README.md`](experiments/07_move_semantics/README.md)
for the lesson index, build commands, and design limitations. The complete
Stage 07 source set can be rebuilt and executed with warnings treated as errors
using [`experiments/07_move_semantics/verify_all.sh`](experiments/07_move_semantics/verify_all.sh).

## Learning and engine implementation status

| Component | Status |
|---|---|
| C++20 compiler and toolchain experiments | Initial set completed |
| Multi-translation-unit compilation, linking, symbols, and ODR experiments | Completed initial set |
| CMake executable and static-library experiments | Completed initial set |
| Stage 01 — C++ fundamentals | Lessons 01–09 implemented, compiled, and run |
| Stage 02 — Object-oriented programming | Lessons 01–12 implemented, compiled, and run |
| Stage 03 — Memory management | Lessons 01–10 implemented, compiled, and run |
| Stage 04 — STL | Lessons 01–15 implemented, compiled, and run |
| Stage 05 — Lambdas and callable objects | Lessons 01–12 implemented, compiled, and run |
| Stage 06 — Templates and generic programming | Lessons 01–12 implemented, compiled, and run |
| Stage 07 — Advanced move semantics | Lessons 01–12 implemented, compiled, and run; final integration executed |
| Graph public interface | Initial declaration scaffold exists |
| CSR graph construction | Planned; not implemented |
| Sequential BFS | Planned; not implemented |
| Sequential PageRank | Planned; not implemented |
| Thread pool and parallel algorithms | Planned; not implemented |
| Automated engine tests and benchmarks | Planned; not implemented |

The learning experiments demonstrate language and design concepts. They do not
constitute a completed graph-processing engine: the BFS and PageRank examples
in Stage 02 are interface/design demonstrations, not full graph algorithms.

## Building the current experiments

### Standalone compiler experiment

Compile generated files into a local `build/` directory so they are not mixed
with source files and are automatically ignored by Git:

```bash
cd experiments/00_environment
mkdir -p build

g++ -std=c++20 -Wall -Wextra -Wpedantic \
    hello.cpp -o build/hello

./build/hello
```

### CMake experiment

```bash
cd experiments/00_environment/cmake_experiment
cmake -S . -B build
cmake --build build -j"$(nproc)"
./build/cmake_experiment
```

The root GraphForge engine does not yet have a configured build target. Its
build instructions will be added when the first implementation milestone is
wired into the root CMake project.

## Git and generated files

Commit source code, headers, documentation, test inputs, and experiment notes.
Do not commit compiler outputs or generated build directories. The root
`.gitignore` excludes nested `build/` directories and common compiled
artifacts. Keep generated executables inside a local `build/` directory; do not
rely on machine-local Git exclude settings for repository-wide ignore rules.

For every new standalone experiment, prefer an output path such as
`build/my_experiment` rather than creating an executable beside its source file.

## Development principles

- Prefer clear ownership and RAII over manual resource management.
- Keep public interfaces small and document their contracts.
- Validate graph inputs and handle boundary cases explicitly.
- Keep sequential implementations as correctness references for parallel ones.
- Never claim a performance improvement without repeatable measurements.
- Record benchmark configuration and results alongside the code that produced them.
