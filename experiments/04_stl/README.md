# Stage 04 — Standard Template Library (STL)

**Status: COMPLETED — Lessons 01–15 implemented, compiled, and executed.**

Stage 04 develops practical knowledge of the C++ standard library for GraphForge:
container behaviour, iterator requirements, algorithms, memory layout, custom
ordering and hashing, and allocator strategies. Each lesson is a focused,
standalone C++20 experiment. Generated executables belong in the local ignored
`build/` directory and are not repository content.

## Learning objectives

By completing this stage, you should be able to:

- Select containers from access patterns, mutation patterns, complexity, and
  memory-layout requirements.
- Explain contiguous, segmented, tree-based, and hash-based storage models.
- Use iterator categories and understand iterator invalidation.
- Apply standard algorithms and understand their iterator requirements.
- Use stack, queue, and priority-queue adaptors for appropriate workloads.
- Represent optional results and alternatives with modern C++ utilities.
- Define correct comparators, hash functions, and equality predicates.
- Use allocators and PMR resources according to object-lifetime and concurrency
  requirements.
- Compare theoretical complexity with measured performance and cache effects.

## Completed lesson sequence

| Lesson | Experiment directory | Topics covered |
|---|---|---|
| 01 | `01_vector/` | Contiguous storage, size/capacity, `reserve`, `resize`, insertion, erasure, traversal, invalidation |
| 02 | `02_array/` | Fixed-size contiguous storage, compile-time extent, `data`, `fill`, array versus vector |
| 03 | `03_deque/` | Double-ended operations, indexed access, segmented storage, deque versus vector |
| 04 | `04_list/` | Doubly linked nodes, bidirectional iterators, iterator stability, insertion/erasure, locality |
| 05 | `05_map/` | Ordered key/value storage, uniqueness, lookup, bounds, range queries, comparator equivalence |
| 06 | `06_unordered_map/` | Hash tables, collisions, buckets, load factor, reserve, rehash, average/worst-case lookup |
| 07 | `07_set/` | Unique ordered values, lookup, bounds, range queries, iterator stability |
| 08 | `08_unordered_set/` | Hash-based membership, uniqueness, buckets, load-factor management, rehashing, lookup benchmark |
| 09 | `09_iterators/` | Iterator categories, traversal, iterator utilities, const/reverse iterators, algorithms, invalidation |
| 10 | `10_algorithms/` | Searching, sorting, stable/partial sorting, bounds, counting, transformation, removal, numeric and min/max algorithms |
| 11 | `11_container_adaptors/` | `std::stack`, `std::queue`, max/min `std::priority_queue`, custom priority ordering, graph use cases |
| 12 | `12_container_selection/` | Big-O versus measured performance, cache locality, memory overhead, container selection benchmark |
| 13 | `13_modern_utilities/` | `std::pair`, `std::tuple`, structured bindings, `std::optional`, `std::variant`, `std::string_view` |
| 14 | `14_custom_comparators_hashing/` | Strict weak ordering, comparator equivalence, custom priority ordering, custom hashes and equality, collisions |
| 15 | `15_allocators_pmr/` | `std::allocator`, PMR containers/resources, monotonic and pool resources, allocation counting |

## Build convention

From an individual lesson directory:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

For performance experiments, compile with optimisation, for example:

```bash
g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic \
    main.cpp -o build/experiment
```

The unordered-set lesson also contains `comparison_benchmark.cpp`; compile it
as a separate executable. The root `.gitignore` excludes every nested `build/`
directory and common compiler outputs. Commit sources and documentation, not
locally generated binaries.

## Recorded performance observations

The following measurements came from one run of the Stage 04 experiments on
the developer's machine. They are useful evidence for the demonstrated
workloads, not portable performance guarantees.

### Container selection benchmark

Configuration: 200,000 elements, 250,000 membership queries, one warm-up and
five measured repetitions; the benchmark reports the median measured time.

| Workload | Container / approach | Observed time |
|---|---|---:|
| Sequential traversal | `std::vector` | 0.041778 ms |
| Sequential traversal | `std::deque` | 0.071175 ms |
| Sequential traversal | `std::list` | 0.776952 ms |
| Membership lookup | Sorted vector + `std::binary_search` | 3.9652 ms |
| Membership lookup | `std::set::contains` | 9.29164 ms |
| Membership lookup | `std::unordered_set::contains` | 0.827445 ms |

All traversal checksums matched. All lookup checksums matched, with 62,500
successful lookups per measured run. The measurements illustrate the effects of
contiguous storage, pointer chasing, hashing, and tree traversal; results can
change with compiler, library, processor, input distribution, and workload.

### Allocation-counting experiment

For a PMR vector of 100,000 `std::uint32_t` elements:

| Configuration | Allocation requests | Cumulative bytes allocated |
|---|---:|---:|
| Without `reserve` | 18 | 1,048,572 bytes |
| With `reserve(100000)` | 1 | 400,000 bytes |

The counting resource reported zero outstanding bytes after each vector was
destroyed. This demonstrates how reserving known capacity avoids repeated
vector growth allocations. The exact growth sequence is standard-library
implementation-dependent.

## GraphForge design implications

These lessons inform, but do not freeze, the engine's implementation choices:

- Use contiguous `std::vector` storage as the initial basis for CSR `offsets`
  and `destinations`.
- Consider a byte-based vector for visited state when internal vertex IDs are
  dense; use a hash-based registry when identifiers are sparse or composite.
- A vector with a head index is a possible cache-friendly BFS frontier; a
  vector-backed stack is a possible iterative DFS frontier.
- Use a min-priority queue for Dijkstra-style processing by tentative distance.
- Use `std::optional` for queries that may have no result and `std::variant`
  for a closed set of graph event types.
- Use `std::string_view` only while the referenced input buffer remains alive.
- Evaluate PMR resources only when object lifetimes and allocation patterns
  justify them; a memory resource does not make a container thread-safe.
- Evaluate CSR for large, mostly static graphs to reduce per-vertex allocation
  overhead and improve sequential edge traversal.

The graph representation and algorithms are still separate engine milestones.
Completing the learning experiments does not mean that CSR, BFS, PageRank, or
parallel execution have been implemented.

## Prerequisites and next stage

Stages 01–03 provide the language, object-design, lifetime, ownership, and
copy/move foundations used here. Stage 05 continues with lambdas and callable
objects, including capture modes and their use with STL algorithms and task
interfaces.

See the [complete learning path](../../docs/LEARNING_PATH.md).
