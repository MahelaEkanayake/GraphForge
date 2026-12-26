# GraphForge

**A high-performance parallel graph-processing engine built with modern C++20.**

GraphForge is an educational systems-programming project focused on the design,
implementation, correctness, and performance measurement of graph-processing
algorithms on multicore CPUs. The project will begin with a compact sequential
engine and progressively introduce parallel execution and performance
optimisation.

> **Project status:** Early development. The environment experiments and the
> first nine C++ fundamentals experiments are complete. The next learning
> stage is object-oriented programming. The initial `Graph` interface is
> present in `include/graphforge/graph.hpp`; its CSR implementation and graph
> algorithms have not yet been completed.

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
│   ├── LEARNING_PATH.md      # C++ learning curriculum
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
committed to GitHub. Its source files and experiment notes are tracked. Generated
executables and build outputs are excluded by `.gitignore`.

## Learning and implementation workflow

The project uses two connected tracks:

1. **Learning laboratory — `experiments/`:** small, isolated programs used to
   understand one C++ concept or systems behaviour at a time.
2. **GraphForge engine — repository root:** reusable production-style code that
   applies those concepts to graph storage, algorithms, parallel execution, and
   performance measurement.

The intended cycle is:

**Learn a concept → run a focused experiment → apply it in GraphForge → test
correctness → measure performance.**

See [the C++ learning path](docs/LEARNING_PATH.md) and
[the engineering plan](docs/PROJECT_PLAN.md).

## Current development status

| Component | Status |
|---|---|
| C++20 compiler and toolchain experiments | Completed initial set |
| Multi-translation-unit compilation and linking | Completed initial set |
| Header guards and ODR experiments | Completed initial set |
| CMake executable and library-target experiments | Completed initial set |
| Stage 01 — C++ fundamentals | Lessons 01–09 implemented and run |
| Stage 02 — Object-oriented programming | Next learning stage; not started |
| Graph public interface | Initial declaration created |
| CSR graph construction | Planned; not implemented |
| Sequential BFS | Planned |
| Sequential PageRank | Planned |
| Thread pool and parallel algorithms | Planned |
| Automated tests and benchmarks | Planned |

Classes and objects are deliberately taught in Stage 02, not repeated in Stage 01.
The Stage 01 stack/heap experiment is an introduction; deeper RAII, ownership,
and smart-pointer design remain in Stage 03.

For the next learning and implementation steps, see [the C++ learning path](docs/LEARNING_PATH.md)
and [the project plan](docs/PROJECT_PLAN.md).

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
Do not commit compiler outputs or generated build directories. The repository
`.gitignore` excludes common compiled artifacts, nested `build/` directories,
and the extensionless executables created by the initial environment exercises.

When adding a new standalone experiment, prefer an output path such as
`build/my_experiment` rather than creating an executable beside its source file.

## Development principles

- Prefer clear ownership and RAII over manual resource management.
- Keep public interfaces small and document their contracts.
- Validate graph inputs and handle boundary cases explicitly.
- Keep sequential implementations as correctness references for parallel ones.
- Never claim a performance improvement without repeatable measurements.
- Record benchmark configuration and results alongside the code that produced them.
