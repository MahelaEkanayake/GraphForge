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

## Curriculum

| Stage | Topics | GraphForge application | Status |
|---|---|---|---|
| 00 — Environment | Compilation, preprocessing, assembly, object files, linking, symbols, translation units, ODR, CMake | Understand how the project is compiled and linked | Initial set completed |
| 01 — C++ fundamentals | Types, variables, scope, functions, references, pointers, `const`, value categories, namespaces | Vertex and edge types; API contracts | In progress / next |
| 02 — Object-oriented programming | Classes, objects, encapsulation, constructors, destructors, invariants, composition, polymorphism | `Graph`, algorithm interfaces, execution components | Planned |
| 03 — Memory management | Stack and heap, object lifetime, RAII, ownership, `unique_ptr`, `shared_ptr`, `weak_ptr` | Safe graph storage and task/resource ownership | Planned |
| 04 — STL | `vector`, `array`, `deque`, `queue`, `unordered_map`, iterators, algorithms, complexity | CSR arrays, BFS frontier, graph utilities | Planned |
| 05 — Lambdas | Capture modes, closures, generic lambdas, callbacks, function objects | Work submission and algorithm callbacks | Planned |
| 06 — Templates | Function/class templates, deduction, specialization, concepts, compile-time constraints | Reusable utilities and typed execution interfaces | Planned |
| 07 — Move semantics | Copy/move constructors, assignment, `std::move`, `std::forward`, ownership transfer | Efficient movement of large graph and task data | Planned |
| 08 — Multithreading | `std::thread`, `std::jthread`, thread lifecycle, joining, worker ownership | Initial worker execution model | Planned |
| 09 — Synchronization | Mutexes, lock guards, `unique_lock`, condition variables, deadlocks | Safe task queues and shared state | Planned |
| 10 — Atomic operations | Atomic types, compare-and-swap, memory ordering, contention | Parallel work coordination and counters | Planned |
| 11 — Futures and promises | `std::future`, `std::promise`, `std::packaged_task`, `std::async` | Result propagation and asynchronous operations | Planned |
| 12 — Parallel programming | Work partitioning, scheduling, data races, reductions, load balancing | Parallel BFS and PageRank | Planned |
| 13 — Performance | Complexity, benchmarking, profiling, cache locality, memory bandwidth, false sharing | Identify and remove measured bottlenecks | Planned |
| 14 — Design patterns | SOLID principles, strategy, factory, executor/thread-pool patterns, dependency management | Keep algorithms and execution backends maintainable | Planned |

## Stage details and completion criteria

### 00 — Environment and build fundamentals

Completed initial experiments cover:

- Preprocessing, compiler output, assembly, object files, linking, and execution.
- Object-file symbols and undefined references.
- Dynamic-library dependencies.
- Multi-source compilation and symbol resolution.
- Header guards and the One Definition Rule (ODR).
- CMake executable and static-library targets.

### 01 — C++ fundamentals

Focus on types, aliases, references, pointers, `const` correctness, scope, and
function interfaces. Completion means being able to explain the lifetime and
ownership of values passed into GraphForge APIs and to choose types deliberately.

### 02–07 — Core language and library skills

Study object modelling, resource lifetime, STL containers, lambdas, templates,
and move semantics. Completion means being able to design a small reusable
component, explain who owns its resources, and test its boundary conditions.

### 08–12 — Concurrency and parallel programming

Progress from thread lifecycle to synchronisation, atomics, asynchronous result
handling, and parallel decomposition. Do not introduce concurrency merely to
increase thread count: first establish a correct sequential reference, then
identify independent work, define ownership, and measure overhead.

### 13–14 — Performance and design

Profile before optimising. Study memory access patterns, cache behaviour,
contention, task granularity, and scalability. Use design patterns only where
they clarify real responsibilities in the engine.

## Learning evidence

Each experiment should ideally include:

- Source code that demonstrates the concept.
- A short `README.md` explaining the goal and how to build/run it.
- Relevant command output or a concise result note (not compiled binaries).
- A brief explanation of the lesson and how it applies to GraphForge.
