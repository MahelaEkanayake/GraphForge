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
| 03 — Memory management | Object/resource lifetime, RAII, allocation, ownership, smart pointers, copy/move operations, Rule of Zero/Three/Five | Safe graph storage and resource ownership | **Completed: Lessons 01–10** |
| 04 — STL | Containers, iterators, algorithms, complexity, invalidation, memory behaviour, utilities, hashing, allocators/PMR | CSR arrays, BFS frontier, graph utilities, graph input and memory strategy | **Completed: Lessons 01–15** |
| 05 — Lambdas | Closures, capture modes, generic/compile-time lambdas, callable objects, lifetime, performance | Algorithm predicates, transformations, callbacks, and task ownership | **Completed: Lessons 01–12** |
| 06 — Templates | Templates, deduction, specialisation, parameter packs, forwarding, type traits, Concepts, compile-time programming | Reusable typed utilities, constrained interfaces, generic graph operations | **Completed: Lessons 01–12** |
| 07 — Advanced move semantics | Value categories, forwarding references, `std::move`, `std::forward`, copy elision | Efficient movement of graph and task data | Planned; extends Stage 03 foundations |
| 08 — Multithreading | `std::thread`, `std::jthread`, thread lifecycle, joining | Initial worker execution model | Planned |
| 09 — Synchronization | Mutexes, locks, condition variables, deadlocks | Safe task queues and shared state | Planned |
| 10 — Atomic operations | Atomics, compare-and-swap, memory ordering, contention | Parallel work coordination and counters | Planned |
| 11 — Futures and promises | Futures, promises, packaged tasks, asynchronous execution | Result propagation and asynchronous operations | Planned |
| 12 — Parallel programming | Work partitioning, scheduling, reductions, data races, load balancing | Parallel BFS and PageRank | Planned |
| 13 — Performance | Benchmarking, profiling, cache locality, memory bandwidth, false sharing | Identify and remove measured bottlenecks | Planned |
| 14 — Design patterns | Strategy, factory, executor/thread-pool patterns, dependency management | Keep algorithms and execution backends maintainable | Planned |

The detailed lesson sequence and build instructions are maintained in each
stage-level README. This document is the cross-stage overview.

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

## Stage 03 — Memory management (completed: Lessons 01–10)

Stage 03 develops object and resource lifetime, RAII, ownership contracts,
smart pointers, copy/move operations, and resource-safe class design. All ten
lesson programs have been implemented, compiled, and run. The AddressSanitizer
leak demonstration was also run and LeakSanitizer reported the intentionally
unreleased allocation.

| Lesson | Experiment | Main concepts |
|---|---|---|
| 01 | Object lifetime and storage duration | Automatic, static, and dynamic storage duration; pointer versus object lifetime |
| 02 | RAII | Resource acquisition in constructors, cleanup in destructors, early return, file-handle ownership |
| 03 | Dynamic memory management | `new`/`delete`, `new[]`/`delete[]`, leaks, dangling pointers, double deletion, sanitizers |
| 04 | `std::unique_ptr` | Exclusive ownership, `make_unique`, transfer, borrowing, reset, arrays |
| 05 | `std::shared_ptr` | Shared ownership, strong reference counts, control-block concepts |
| 06 | `std::weak_ptr` | Non-owning observation, `lock()`, expired references, cycle prevention |
| 07 | Ownership and resource management | Owning versus borrowing APIs, references, optional pointers, ownership transfer |
| 08 | Copy semantics | Shallow/deep copy, copy constructor, copy assignment, self-assignment |
| 09 | Move semantics | Rvalue references, `std::move`, move construction/assignment, moved-from state |
| 10 | Rule of Zero, Three and Five | Manual resource-management rules and `std::vector`-based Rule of Zero |

See [`experiments/03_memory_management/README.md`](../experiments/03_memory_management/README.md)
for the detailed lesson index, sanitizer command, and GraphForge design guidance.

Stage 03 introduces move operations as part of resource ownership. Stage 07
later revisits value categories, forwarding references, perfect forwarding,
copy elision, and the interaction between `noexcept` and generic code.

## Stage 04 — Standard Template Library (completed: Lessons 01–15)

Stage 04 has 15 implemented, compiled, and executed C++20 experiments. It
covers sequence and associative containers, iterators and invalidation, STL
algorithms, container adaptors, complexity and memory behaviour, modern
utilities, custom comparators and hashing, and allocators/PMR.

| Lesson | Topic | Main concepts |
|---|---|---|
| 01 | `std::vector` | Contiguous storage, size/capacity, reserve/resize, insertion and invalidation |
| 02 | `std::array` | Fixed extent, contiguous storage, `data`, `fill` |
| 03 | `std::deque` | Efficient end operations, random access, segmented storage |
| 04 | `std::list` | Linked nodes, bidirectional traversal, iterator stability and locality |
| 05 | `std::map` | Ordered key/value storage, lookup, bounds and comparator equivalence |
| 06 | `std::unordered_map` | Hashing, collisions, buckets, load factor and rehashing |
| 07 | `std::set` | Unique ordered values, lookup and range operations |
| 08 | `std::unordered_set` | Hash-based membership, uniqueness and bucket management |
| 09 | Iterators | Categories, utilities, const/reverse traversal and invalidation |
| 10 | STL algorithms | Search, sort, transform, erase/remove, numeric and min/max operations |
| 11 | Container adaptors | Stack, queue, max/min priority queues and graph use cases |
| 12 | Container selection | Big-O, cache locality, memory overhead and measured comparisons |
| 13 | Modern utilities | Pair, tuple, optional, variant and string view |
| 14 | Custom comparators and hashing | Strict weak ordering, custom hash and equality predicates |
| 15 | Allocators and PMR | Standard allocators, memory resources, monotonic and pool allocation |

The stage guide is
[`experiments/04_stl/README.md`](../experiments/04_stl/README.md). The recorded
container benchmark showed substantially faster sequential traversal for a
vector than for a list in the tested workload, while unordered-set lookup was
fastest among the three tested membership approaches. The allocation experiment
reduced PMR vector allocation requests from 18 to 1 by reserving known capacity.
These are machine- and workload-specific observations, not universal
performance guarantees.

For GraphForge, the stage informs the initial use of contiguous vectors for CSR
arrays, a dense visited vector, vector-backed traversal frontiers where
appropriate, a min-priority queue for distance-ordered work, and PMR only when
allocation patterns and object lifetimes justify it. The graph engine itself
remains a separate implementation track.

## Stage 05 — Lambdas and callable objects (completed: Lessons 01–12)

Stage 05 has 12 implemented, compiled, and executed C++20 experiments. It
covers closure types and objects; value, reference, default, mixed, init, and
move captures; mutable and generic lambdas; explicit return types; `constexpr`
and `consteval`; STL algorithm callables; capture lifetime; function objects;
`std::function` and type erasure; and callable performance measurements.

| Lesson | Experiment | Main concepts |
|---|---|---|
| 01 | Lambda basics | Syntax, closure objects/types, call operators, return deduction |
| 02 | Value and reference capture | Snapshot versus original-object access, mutation, lifetime basics |
| 03 | Default capture modes | `[=]`, `[&]`, mixed captures, global/static variables, `this` considerations |
| 04 | Mutable lambdas | Non-const call operator, captured state, closure copying |
| 05 | Init and move captures | Init expressions, move ownership, `unique_ptr`, move-only closures |
| 06 | Generic lambdas | `auto` parameters, generic call operators, generic predicates and comparators |
| 07 | Explicit return and compile-time lambdas | Trailing return types, `constexpr`, `consteval`, `static_assert` |
| 08 | Lambdas with STL algorithms | Predicates, comparators, transformations, reductions, erase-remove |
| 09 | Lambda lifetime | Dangling captures, raw pointers, `this`/`*this`, `shared_ptr`/`weak_ptr` |
| 10 | Function objects and `std::function` | Functors, function pointers, type erasure, callbacks, move-only limitation |
| 11 | Lambda performance | Closure size, copy/move costs, optimized callable microbenchmark |
| 12 | GraphForge integration | Sequential adjacency-list analysis using reusable lambdas and STL algorithms |

See [`experiments/05_lambdas/README.md`](../experiments/05_lambdas/README.md)
for the experiment directory names, build commands, measured observations,
and GraphForge design implications. The final graph example is a standalone
sequential demonstration; it does not implement the production CSR engine,
BFS, PageRank, or parallel execution.

The Stage 11 benchmark records one debug and one optimized run using five
million state-dependent calls per repetition and five repetitions. The three
callable approaches produced matching checksums. The measured times are
machine- and workload-specific; the stage guide records the values and
benchmark limitations. The initial optimized benchmark was discarded because
its predictable loop could be optimized away.

## Stage 06 — Templates and generic programming (completed: Lessons 01–12)

Stage 06 progresses from basic function and class templates to constrained
generic interfaces and compile-time programming. All 12 lesson programs
have been implemented, compiled, and executed with C++20 and compiler
warnings enabled. The final lesson integrates the techniques in a small
GraphForge-style component.

| Lesson | Experiment | Main concepts |
|---|---|---|
| 01 | Function templates | Function-template syntax, deduction, explicit arguments, generic operations |
| 02 | Template argument deduction | By-value, reference, pointer, const-reference, and forwarding-reference deduction |
| 03 | Multiple template parameters | Multiple type parameters, mixed-type operations, non-type parameters, array extents |
| 04 | Class templates | Class-template instantiation, generic value/pair/container types, const access and insertion |
| 05 | Template specialisation | Primary, full and partial class-template specialisation; function-template overloading |
| 06 | Variadic templates | Parameter packs, `sizeof...`, recursive expansion, base cases, generic event logging |
| 07 | Parameter packs and fold expressions | Unary/binary left/right folds, logical and comma folds, empty-pack identities |
| 08 | Perfect forwarding | Forwarding references, reference collapsing, `std::move`, `std::forward`, `decltype(auto)`, factories |
| 09 | Type traits | Type properties, transformations, conditional types, convertibility and constructibility |
| 10 | Concepts and constraints | Standard/custom Concepts, requires-clauses, requires-expressions, constrained overloads |
| 11 | Template metaprogramming | Recursive template computation, `constexpr`, `consteval`, integer/index sequences, tuple expansion |
| 12 | GraphForge template integration | Constrained metric series, graph-node storage, forwarding, generic invocation, event logging, compile-time indices |

The stage guide is
[`experiments/06_templates/README.md`](../experiments/06_templates/README.md).
Its integration example is a learning component, not the production CSR
engine: it does not implement graph edges, adjacency storage, BFS, PageRank,
or parallel execution. The guide documents the vector-reference invalidation
and numeric-precision considerations of the demonstration.

## Stage 07 — Advanced move semantics

Stage 07 provides a deeper treatment of value categories, forwarding
references, `std::move`, `std::forward`, and copy elision. It extends the
resource-ownership move operations introduced in Stage 03 and builds on the
perfect-forwarding foundations studied in Stage 06.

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
