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
5. Record the result and important lessons in the experiment folder or its
   stage-level README.
6. Apply the concept to GraphForge only when the design needs it.

Compile generated programs into a local `build/` directory inside the relevant
experiment. The repository `.gitignore` excludes these directories while
keeping source code and Markdown notes visible on GitHub.

## Curriculum and current progress

| Stage | Focus | GraphForge application | Status |
|---|---|---|---|
| 00 — Environment | Compilation pipeline, object files, linking, symbols, translation units, ODR, CMake | Understand how the project is compiled and linked | Initial experiment set completed |
| 01 — C++ fundamentals | Types, operators, control flow, functions, references, pointers, `const`, arrays, strings, scope, lifetime, introductory allocation | Vertex/edge types and safe API usage | **Completed: Lessons 01–09** |
| 02 — Object-oriented programming | Classes, encapsulation, constructors, composition, inheritance, polymorphism, interfaces, SOLID | Design the `Graph` type and reusable components | **Completed: Lessons 01–12** |
| 03 — Memory management | Object/resource lifetime, RAII, ownership, smart pointers, exception safety, Rule of Zero/Three/Five | Safe graph storage and resource ownership | **Next learning stage** |
| 04 — STL | Containers, iterators, algorithms, complexity | CSR arrays, BFS frontier, graph utilities | Planned |
| 05 — Lambdas | Capture modes, closures, generic lambdas, callbacks | Work submission and algorithm callbacks | Planned |
| 06 — Templates | Function/class templates, deduction, specialisation, concepts | Reusable utilities and typed execution interfaces | Planned |
| 07 — Move semantics | Value categories, copy/move constructors and assignment, `std::move`, `std::forward` | Efficient movement of graph and task data | Planned; builds on Stage 03 foundations |
| 08 — Multithreading | `std::thread`, `std::jthread`, thread lifecycle, joining, worker ownership | Initial worker execution model | Planned |
| 09 — Synchronization | Mutexes, lock guards, `unique_lock`, condition variables, deadlocks | Safe task queues and shared state | Planned |
| 10 — Atomic operations | Atomic types, compare-and-swap, memory ordering, contention | Parallel work coordination and counters | Planned |
| 11 — Futures and promises | `std::future`, `std::promise`, `std::packaged_task`, `std::async` | Result propagation and asynchronous operations | Planned |
| 12 — Parallel programming | Work partitioning, scheduling, data races, reductions, load balancing | Parallel BFS and PageRank | Planned |
| 13 — Performance | Benchmarking, profiling, cache locality, memory bandwidth, false sharing | Identify and remove measured bottlenecks | Planned |
| 14 — Design patterns | Strategy, factory, executor/thread-pool patterns, dependency management | Keep algorithms and execution backends maintainable | Planned |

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

The Stage 01 experiments have been created, compiled, and run. Lesson-level
notes and build commands are in the individual lesson directories.

## Stage 02 — Object-oriented programming (completed: Lessons 01–12)

Stage 02 builds from simple classes to object relationships, runtime
polymorphism, and maintainable interfaces. All 12 lesson programs have been
implemented, compiled, and run with C++20 and compiler warnings enabled.

| Lesson | Experiment | Main concepts |
|---|---|---|
| 01 | Classes and objects | Class/object distinction, members, member functions, object state |
| 02 | Constructors and destructors | Initialiser lists, object construction, scope and destruction order |
| 03 | Encapsulation and access control | `private`, `public`, getters, controlled mutation, invariants |
| 04 | `this` pointer and member functions | `this`, const member functions, `*this`, chaining, object identity |
| 05 | Static members | Shared class-level data and static member functions |
| 06 | Composition and aggregation | Member-object ownership/lifetime and non-owning associations |
| 07 | Inheritance | Base/derived classes, access modes, construction/destruction order |
| 08 | Function overriding and polymorphism | Virtual functions, `override`, base references, runtime dispatch |
| 09 | Virtual functions and dynamic binding | Static/dynamic binding, hiding versus overriding, vtable/vptr concepts |
| 10 | Abstract classes and interfaces | Pure virtual functions, abstract classes, interface-style contracts |
| 11 | Virtual destructors | Safe polymorphic destruction and `std::unique_ptr` through a base type |
| 12 | SOLID principles | SRP, OCP, LSP, ISP, DIP, focused interfaces and dependency inversion |

The experiment index and build convention are documented in
[`experiments/02_object_oriented_programming/README.md`](../experiments/02_object_oriented_programming/README.md).
The OOP examples use graph-algorithm names to illustrate design. They do not
implement complete BFS or PageRank computations.

## Stage 03 — Memory management (next)

Stage 03 develops resource ownership and lifetime in depth. It will cover
owning versus non-owning handles, RAII, `std::unique_ptr`, `std::shared_ptr`,
`std::weak_ptr`, copy operations, exception safety, and the Rule of
Zero/Three/Five. The introductory `unique_ptr` example in Stage 02 is a starting
point, not a substitute for this stage.

The stage guide is
[`experiments/03_memory_management/README.md`](../experiments/03_memory_management/README.md).
Stage 07 later revisits move semantics, value categories, and forwarding in
greater depth; Stage 03 introduces only the ownership and move-operation
foundations needed for resource management.

## Stages 04–07 — Standard library and modern C++

Study the STL systematically, then lambdas, templates, and move semantics.
Completion means being able to select suitable containers, understand their
complexity and invalidation rules, write generic reusable components, and avoid
unnecessary copying.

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

Each stage should include source code that demonstrates its concepts and a
stage-level README explaining the objectives, lesson map, and build convention.
Where useful, add lesson-level notes, concise observed results, and an
explanation of how the concept applies to GraphForge. Do not commit compiled
binaries or generated build directories.
