# GraphForge Engineering Plan

## Objective

Build a correct and measurable C++20 graph-processing engine, starting with
sequential algorithms and extending it to multicore execution. Correctness,
clear interfaces, reproducible measurements, and documented trade-offs take
priority over adding features without validation.

## Milestones

| Milestone | Deliverable | Main concepts | Status |
|---|---|---|---|
| M0 — Repository and learning setup | Repository layout, learning experiments, documentation, ignore rules | Toolchain, compilation, linking, CMake, C++ foundations, OOP, resource management, STL, lambdas, templates, generic programming, and advanced move semantics | Learning stages 00–07 recorded; **complete for the current setup** |
| M1 — Graph storage | Validated CSR graph representation and tests | Classes, `std::vector`, `std::span`, RAII, input validation | Interface scaffold only |
| M2 — Sequential BFS | BFS implementation with deterministic correctness tests | Queue/frontier, complexity, const access | Planned |
| M3 — Sequential PageRank | Iterative PageRank implementation with convergence criteria | Numerical computation, vector operations | Planned |
| M4 — Graph inputs and generators | Small sample inputs and deterministic synthetic graph generation | STL, templates, random generation | Planned |
| M5 — Execution infrastructure | Reusable thread pool/task executor with lifecycle tests | Threads, mutexes, condition variables, RAII | Planned |
| M6 — Parallel algorithms | Parallel PageRank and an explored parallel BFS strategy | Atomics, synchronisation, task partitioning | Planned |
| M7 — Performance evaluation | Repeatable sequential/parallel benchmark suite | Profiling, cache locality, throughput, scaling | Planned |
| M8 — Hardening and documentation | Edge-case tests, sanitiser runs, design and benchmark reports | Testing discipline and engineering communication | Planned |

## Learning progress

The learning laboratory and the engine implementation are related but separate
tracks. Completing a language-learning stage does not mean that the corresponding
engine component is implemented.

- Stage 00 — Environment and build fundamentals: initial experiment set
  completed and recorded. It covers preprocessing, object files, linking,
  symbols, translation units, ODR, and CMake.
- Stage 01 — C++ fundamentals: Lessons 01–09 completed. The experiments cover
  types and aliases; operators; conditions and loops; functions; references
  and pointers; const correctness; arrays and strings; scope and lifetime; and
  introductory stack/heap allocation.
- Stage 02 — Object-oriented programming: Lessons 01–12 completed. The
  experiments cover classes, constructors/destructors, encapsulation,
  composition/aggregation, inheritance, polymorphism, abstract interfaces,
  virtual destructors, and SOLID principles.
- Stage 03 — Memory management: Lessons 01–10 completed. The experiments cover
  object lifetime, RAII, dynamic allocation and leak detection, smart pointers,
  ownership/borrowing, copy and move operations, and the Rule of Zero/Three/Five.
- Stage 04 — Standard Template Library: Lessons 01–15 completed. The experiments
  cover sequence and associative containers, iterators, algorithms, container
  adaptors, complexity and cache locality, modern utilities, custom comparators
  and hashing, and allocators/PMR. The stage includes container and allocation
  measurements; these are recorded as machine-specific observations.
- Stage 05 — Lambdas and callable objects: Lessons 01–12 completed. The
  experiments cover closure objects, capture modes, mutable/init/move captures,
  generic and compile-time lambdas, STL algorithm integration, lifetime and
  ownership, function objects, `std::function`, performance measurements, and a
  standalone sequential GraphForge-style analysis. The benchmark observations
  are recorded with their workload and portability limitations.
- Stage 06 — Templates and generic programming: Lessons 01–12 completed. The
  experiments cover function/class templates, argument deduction, template
  specialisation, variadic packs, fold expressions, perfect forwarding, type
  traits, C++20 Concepts and constraints, and compile-time programming. The
  final lesson integrates constrained metric storage, graph-node insertion,
  generic invocation, event logging, and compile-time node indices. This is a
  learning component; it does not complete the production CSR engine.
- Stage 07 — Advanced move semantics and resource management: Lessons 01–12
  completed. The experiments cover value categories, move construction and
  assignment, `noexcept`, moved-from invariants, move-only types, copy elision,
  move iterators, perfect forwarding, smart-pointer ownership, custom deleters,
  RAII file handling, and exception cleanup. The final standalone integration
  demonstrates move-aware task creation, transfer between single-threaded task
  queues, snapshot creation, and RAII audit logging. It does not implement a
  production thread-safe executor or the CSR graph engine.
- Stages 08–14 — Multithreading, synchronisation, atomics, asynchronous result
  handling, parallel programming, performance engineering, and design patterns:
  planned.

The current learning status is maintained in
[`LEARNING_PATH.md`](LEARNING_PATH.md) and the per-stage experiment READMEs.

## M1 — CSR graph storage

The first engine component is a directed graph represented with two contiguous
arrays:

- `offsets`: length `V + 1`; the outgoing neighbours of vertex `v` occupy the
  half-open range `[offsets[v], offsets[v + 1])`.
- `destinations`: length `E`; stores the destination vertex for every edge.

The initial public declaration is in `include/graphforge/graph.hpp`. It
currently declares a `Graph` class, a 32-bit vertex identifier, an edge pair,
vertex/edge count accessors, and a read-only `std::span` neighbour view. The
constructor is declared to accept `const std::vector<Edge>&`. The declaration
is a scaffold only: the implementation, input validation, and tests remain to
be written.

Construction is expected to take O(V + E) time using edge counts, prefix sums,
and a fill pass. This complexity and the input contract must be verified by
implementation and tests.

### M1 acceptance criteria

- Reject edges whose source or destination is outside `[0, V)`.
- Correctly represent isolated vertices and vertices with no outgoing edges.
- Preserve a documented edge-order policy within each source's adjacency range.
- Return an empty neighbour view for vertices with no outgoing edges.
- Throw a documented exception for an invalid vertex query.
- Pass tests for an empty graph, a single vertex, a known graph, invalid edges,
  and invalid neighbour queries.
- Run with compiler warnings and sanitiser checks where available.

## Algorithm plan

### Sequential BFS

- Define the graph direction and source-vertex contract.
- Use a queue or frontier and a visited/distance representation.
- Test disconnected graphs, isolated vertices, cycles, self-loops, and invalid
  source vertices.
- Treat this implementation as the correctness reference for later work.

### Sequential PageRank

- Document damping factor, iteration limit, convergence tolerance, and sink-node
  handling before implementing the update loop.
- Validate probability mass and convergence behaviour on small deterministic
  graphs.
- Keep numerical tolerances explicit in tests.

## Parallel execution plan

Build and validate a sequential reference before implementing parallel work.
For each parallel algorithm, document:

- The unit of work and partitioning strategy.
- Shared versus thread-local state.
- Synchronisation and memory-ownership rules.
- Termination and error propagation behaviour.
- Correctness comparison against the sequential reference.
- Benchmark input, compiler/build mode, thread count, and measurement method.

Parallel execution is not assumed to be faster for every graph size. Scheduling,
synchronisation, and memory-bandwidth costs must be measured.

## Benchmarking principles

- Use deterministic graph inputs and record graph size and structure.
- Separate graph construction time from algorithm execution time.
- Warm up where appropriate and perform repeated runs.
- Report a summary such as median or distribution, not only the best run.
- Record compiler version, optimisation mode, CPU/thread count, and benchmark
  parameters.
- Compare sequential and parallel results for correctness as well as speed.

## Scope boundaries

GraphForge focuses on CPU-side parallel graph processing and modern C++ systems
programming. It is not intended to duplicate the separate FPGA market-data or
CUDA financial-risk projects.
