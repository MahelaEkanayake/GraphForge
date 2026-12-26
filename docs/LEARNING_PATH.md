# GraphForge C++ Learning Path

This curriculum develops the C++ skills needed to implement and optimise
GraphForge. The `experiments/` directory is a permanent, version-controlled
learning laboratory; it is not a disposable build directory.

## How to use the learning laboratory

For each topic:

1. Read the concept and identify the problem it solves.
2. Write a small experiment in the matching folder.
3. Compile with warnings enabled and run it.
4. Inspect behaviour with suitable tools when useful (for example, `nm`,
   `objdump`, sanitizers, or a debugger).
5. Record the result and any important lesson in that experiment folder.
6. Apply the concept to GraphForge only when the design needs it.

Compile generated programs into a local `build/` directory inside the relevant
experiment. The repository `.gitignore` excludes these directories while
keeping source code and Markdown notes visible on GitHub.

## Curriculum and current progress

| Stage | Focus | GraphForge application | Status |
|---|---|---|---|
| 00 — Environment | Compilation pipeline, object files, linking, symbols, translation units, ODR, CMake | Understand how the project is compiled and linked | Initial experiment set completed |
| 01 — C++ fundamentals | Types, operators, control flow, functions, references, pointers, `const`, arrays, strings, scope, lifetime, introductory allocation | Vertex/edge types and safe API usage | **Completed: Lessons 01–09** |
| 02 — Object-oriented programming | Classes, objects, encapsulation, constructors, destructors, invariants, composition, inheritance, polymorphism | Design the `Graph` type and reusable components | **Next stage — not started** |
| 03 — Memory management | Object lifetime in depth, RAII, ownership, smart pointers, exception safety, Rule of Zero/Three/Five | Safe graph storage and task/resource ownership | Planned |
| 04 — STL | `vector`, `array`, `deque`, `queue`, `unordered_map`, iterators, algorithms, complexity | CSR arrays, BFS frontier, graph utilities | Planned |
| 05 — Lambdas | Capture modes, closures, generic lambdas, callbacks, function objects | Work submission and algorithm callbacks | Planned |
| 06 — Templates | Function/class templates, deduction, specialization, concepts, compile-time constraints | Reusable utilities and typed execution interfaces | Planned |
| 07 — Move semantics | Value categories, copy/move constructors and assignment, `std::move`, `std::forward` | Efficient movement of large graph and task data | Planned |
| 08 — Multithreading | `std::thread`, `std::jthread`, thread lifecycle, joining, worker ownership | Initial worker execution model | Planned |
| 09 — Synchronization | Mutexes, lock guards, `unique_lock`, condition variables, deadlocks | Safe task queues and shared state | Planned |
| 10 — Atomic operations | Atomic types, compare-and-swap, memory ordering, contention | Parallel work coordination and counters | Planned |
| 11 — Futures and promises | `std::future`, `std::promise`, `std::packaged_task`, `std::async` | Result propagation and asynchronous operations | Planned |
| 12 — Parallel programming | Work partitioning, scheduling, data races, reductions, load balancing | Parallel BFS and PageRank | Planned |
| 13 — Performance | Benchmarking, profiling, cache locality, memory bandwidth, false sharing | Identify and remove measured bottlenecks | Planned |
| 14 — Design patterns | SOLID principles, strategy, factory, executor/thread-pool patterns, dependency management | Keep algorithms and execution backends maintainable | Planned |

## Stage 00 — Environment and build fundamentals

The initial experiment set covers:

- Preprocessing, compiler output, assembly, object files, linking, and execution.
- Object-file symbols, undefined references, and dynamic-library dependencies.
- Multi-source compilation and symbol resolution.
- Header guards, translation units, and the One Definition Rule (ODR).
- CMake executable targets, static-library targets, include directories, and
  target dependencies.

See [`experiments/00_environment/README.md`](../experiments/00_environment/README.md).

## Stage 01 — C++ fundamentals (completed: Lessons 01–09)

Stage 01 establishes the language foundations used by later stages. Its nine
experiments are recorded under
[`experiments/01_cpp_fundamentals/`](../experiments/01_cpp_fundamentals/README.md):

| Lesson | Experiment | Main concepts |
|---|---|---|
| 01 | Types and aliases | Fundamental and fixed-width types, variables, signed/unsigned values, `using`, `std::pair`, `sizeof`, numeric limits |
| 02 | Operators and expressions | Arithmetic, assignment, comparisons, logical and bitwise operators, shifts, increments, precedence, unsigned wraparound |
| 03 | Conditions and loops | `if`/`else`, `switch`, `for`, `while`, `do-while`, range-based loops, `break`, `continue` |
| 04 | Functions | Declarations, definitions, return types, parameters, pass by value, overloading, recursion |
| 05 | References and pointers | Addresses, references, pointer dereferencing/reassignment, `nullptr`, parameter passing |
| 06 | Const correctness | Const objects/references, pointer-to-const, const pointer, const pointer-to-const, read-only APIs |
| 07 | Arrays and strings | C-style arrays, `std::array`, introductory `std::vector`, C strings, `std::string`, `std::string_view` |
| 08 | Scope and lifetime | Block/namespace scope, automatic and static storage duration, object lifetime, safe return-by-value |
| 09 | Stack and heap | Automatic vs dynamic storage, `new`/`delete`, dynamic arrays, `std::vector`, introductory `std::unique_ptr` and ownership transfer |

The Stage 01 experiments have been created, compiled, and run. The detailed
notes and build commands are in each lesson's `README.md`.

### Deliberate boundaries between stages

- **Classes and objects belong to Stage 02.** They are not a Stage 01 lesson.
  The initial `Graph` header is a project scaffold, not evidence that the OOP
  curriculum has already been completed.
- **Stage 01 introduces** stack/heap terminology, manual allocation, vectors,
  and `unique_ptr` at a basic level. **Stage 03 revisits memory management in
  depth**, including RAII design, ownership semantics, exception safety, and
  smart-pointer selection.
- `std::vector` and `std::string_view` appear as introductory examples in
  Stage 01. Stage 04 studies the STL containers, iterators, algorithms, and
  complexity more systematically.

## Stage 02 — Object-oriented programming (next)

The next stage is dedicated to class-based design. It will cover:

- Classes, objects, data members, member functions, and access control.
- Constructors, member-initializer lists, destructors, and object invariants.
- `this`, const member functions, static members, and object relationships.
- Composition and aggregation before inheritance.
- Inheritance, overriding, virtual functions, dynamic binding, abstract classes,
  interfaces, and virtual destructors.
- Applying encapsulation and object design to GraphForge's `Graph` interface.

Experiments belong in
[`experiments/02_object_oriented_programming/`](../experiments/02_object_oriented_programming/README.md).

## Stages 03–07 — Resource management and modern C++

Study resource ownership and lifetime in depth, then the STL, lambdas, templates,
and move semantics. Completion means being able to design a reusable component,
explain who owns its resources, avoid unnecessary copies, and test boundary
conditions.

## Stages 08–12 — Concurrency and parallel programming

Progress from thread lifecycle to synchronisation, atomics, asynchronous result
handling, and parallel decomposition. Do not introduce concurrency merely to
increase thread count: first establish a correct sequential reference, then
identify independent work, define ownership, and measure overhead.

## Stages 13–14 — Performance and design

Profile before optimising. Study memory access patterns, cache behaviour,
contention, task granularity, and scalability. Use design patterns only where
they clarify real responsibilities in the engine.

## Learning evidence

Each experiment should ideally include:

- Source code that demonstrates the concept.
- A `README.md` explaining the goal, concepts, and build/run commands.
- A concise result note or observed output (not compiled binaries).
- A short explanation of the lesson and how it applies to GraphForge.
