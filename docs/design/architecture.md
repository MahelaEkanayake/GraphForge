# GraphForge Architecture (Planned)

## Design direction

GraphForge will be organised as a reusable graph-processing library, a small
command-line application, tests, and benchmarks. The design separates graph
data representation from algorithms and execution policy.

```text
                 +----------------------+
                 |   Command-line app   |
                 +----------+-----------+
                            |
                            v
+---------------------------+---------------------------+
|                 GraphForge library                    |
|                                                       |
|  +----------------+  +-----------------------------+ |
|  | Graph / CSR    |  | Algorithms                  | |
|  | representation |  | BFS, PageRank               | |
|  +----------------+  +-----------------------------+ |
|                                      |                |
|                                      v                |
|                           +----------------------+   |
|                           | Execution facilities |   |
|                           | sequential / parallel|   |
|                           +----------------------+   |
+-------------------------------------------------------+
             ^                         ^
             |                         |
        correctness tests         benchmarks
```

This is a target architecture, not a claim that all components already exist.

## Component responsibilities

### Graph representation

Owns the vertex and edge storage, validates graph construction inputs, and
provides read-only adjacency access. The initial representation is directed
CSR to provide contiguous storage for outgoing adjacency lists.

### Algorithms

Contains graph algorithms independently of the command-line interface. Each
algorithm should have a clearly documented input contract and a sequential
reference implementation before parallel variants are introduced.

### Execution facilities

Provides reusable mechanisms for executing independent work. The initial
parallel design is expected to use standard C++ threading facilities. The
thread pool and task scheduling policy will be selected and tested during the
concurrency milestones.

### Application

Parses command-line arguments, selects graph inputs and algorithms, and prints
results or benchmark summaries. It should not own core graph-algorithm logic.

### Tests and benchmarks

Tests verify behaviour and invariants. Benchmarks measure runtime and resource
costs. They must remain separate: benchmark results are not substitutes for
correctness tests.

## Planned dependency direction

- The graph representation should not depend on algorithms or the application.
- Algorithms may depend on the public graph interface.
- Execution facilities should provide reusable scheduling primitives rather
  than hard-code one graph algorithm.
- The application may depend on the library.
- Tests and benchmarks may depend on public library interfaces.

## Current implementation status

At the time of this document, only the initial `Graph` header declaration is
present. The root CMake build, implementation source files, algorithms,
execution facilities, tests, and benchmark executable are still to be added.
