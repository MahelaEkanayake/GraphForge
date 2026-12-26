# Stage 04 — Standard Template Library (STL)

**Status: Next learning stage — planned; experiments have not started.**

Stage 04 studies the standard containers and algorithms that will support
GraphForge's graph representation and graph-processing operations. Stage 01
introduced a few standard-library types; this stage examines container
behaviour, complexity, iterator use, invalidation rules, and selection trade-offs
systematically.

## Learning objectives

By the end of this stage, be able to:

- Select a container based on access patterns, mutation patterns, and
  complexity requirements.
- Explain the difference between contiguous and node-based storage.
- Use sequence and associative containers appropriately.
- Traverse containers using iterators and range-based loops.
- Apply standard algorithms rather than writing unnecessary hand-crafted loops.
- Understand iterator, pointer, and reference invalidation at a practical level.
- Relate container choice and memory layout to GraphForge's CSR representation,
  BFS frontier, and auxiliary indices.

## Planned lesson sequence

| Lesson | Topic | Main concepts |
|---|---|---|
| 01 | `std::vector` | Contiguous storage, size/capacity, growth, `reserve`, `resize`, insertion, erasure, invalidation |
| 02 | `std::array` | Fixed-size storage, compile-time extent, comparison with built-in arrays and vectors |
| 03 | `std::deque` | Double-ended growth, indexed access, trade-offs versus vector |
| 04 | `std::list` | Node-based storage, iterator stability, insertion/erasure, locality and complexity trade-offs |
| 05 | `std::map` | Ordered key/value storage, lookup and update complexity, comparator ordering |
| 06 | `std::unordered_map` | Hash tables, hashing, collisions, load factor, rehashing, average versus worst-case complexity |
| 07 | `std::set` | Unique ordered keys, membership, insertion and erasure |
| 08 | `std::unordered_set` | Hash-based membership, uniqueness, load factor and rehashing |
| 09 | Iterators | Iterator categories, begin/end, const iterators, iterator invalidation, iterator-based traversal |
| 10 | STL algorithms | `find`, `count`, `sort`, `transform`, `accumulate`, predicates, algorithm composition |
| 11 | Complexity and container selection | Big-O analysis, cache locality, memory overhead, invalidation, choosing containers for workload |

The lesson sequence is a plan and may be refined as experiments are developed.
The stage will be marked complete only after its experiments have been
implemented, compiled, and run.

## GraphForge application

- Use `std::vector` as the initial candidate for CSR `offsets` and
  `destinations`, because CSR relies on contiguous arrays and indexed access.
- Compare `std::vector` with `std::deque` and `std::list` for specific
  operations rather than assuming insertion complexity alone determines
  performance.
- Evaluate `std::queue` or a vector-backed frontier for BFS, depending on the
  required operations and measured behaviour.
- Use ordered or unordered associative containers only where graph metadata,
  lookup requirements, or indexing justify them.
- Use standard algorithms where they improve clarity without obscuring the
  performance-critical work.
- Record complexity and invalidation constraints alongside container choices.

Container selection must follow the access and mutation patterns of the
algorithm. Asymptotic complexity is important, but contiguous layout, allocation
behaviour, cache locality, and measured workload characteristics also matter.

## Build convention

Each lesson will use a focused standalone experiment. From an individual
lesson directory, compile into its ignored local `build/` directory:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

Do not commit generated executables or build directories.

## Prerequisites

Stages 01–03 establish the language, object-design, lifetime, ownership, and
copy/move foundations used here. In particular, review the Stage 03 lessons on
RAII, `std::vector` as a Rule-of-Zero member, and move semantics before studying
container growth and invalidation.

See the [complete learning path](../../docs/LEARNING_PATH.md).
