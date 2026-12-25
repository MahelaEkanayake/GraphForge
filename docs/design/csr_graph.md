# CSR Graph Representation

## Purpose

Compressed Sparse Row (CSR) stores a graph's outgoing adjacency lists in two
contiguous arrays. It avoids one separately allocated container per vertex and
provides compact neighbour ranges suitable for repeated traversal.

## Representation

For a directed graph with `V` vertices and `E` edges:

- `offsets` contains `V + 1` entries.
- `destinations` contains `E` vertex identifiers.
- The outgoing neighbours of vertex `v` are
  `destinations[offsets[v] ... offsets[v + 1])`.

The final offset must equal `E`.

## Worked example

Consider these directed edges:

```text
(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (4, 5)
```

The adjacency lists and CSR arrays are:

| Vertex | Neighbours |
|---|---|
| 0 | 1, 2 |
| 1 | 3 |
| 2 | 3 |
| 3 | 4 |
| 4 | 5 |
| 5 | (empty) |

```text
offsets      = [0, 2, 3, 4, 5, 6, 6]
destinations = [1, 2, 3, 3, 4, 5]
```

For vertex `0`, `offsets[0] == 0` and `offsets[1] == 2`, so its neighbour
range is `destinations[0..2)`, containing `1` and `2`.

## Construction algorithm

A standard construction uses three passes after initialising the offset counts:

1. Count the outgoing edges for each source vertex in `offsets[source + 1]`.
2. Compute the prefix sum so each vertex has the starting offset of its range.
3. Allocate `destinations` to `E` entries and fill each source's range using a
   temporary cursor array initialised from the offsets.

The intended time complexity is O(V + E); storage is O(V + E).

## Input and API contract to implement

- The graph is directed: `(u, v)` means an outgoing edge from `u` to `v`.
- Both endpoints must be in the valid range `[0, V)`.
- A vertex with no outgoing edges has an empty neighbour range.
- An empty graph with `V == 0` and no edges should be representable.
- The handling of duplicate edges and preservation of input order should be
  explicitly documented and tested during M1.
- Neighbour access is read-only and should not copy the adjacency range.
- Querying a vertex outside `[0, V)` should report an error according to the
  public API's documented exception contract.

## Current header declaration

`include/graphforge/graph.hpp` currently declares:

- `Graph::Vertex` as `std::uint32_t`.
- `Graph::Edge` as `std::pair<Vertex, Vertex>`.
- A constructor taking `std::size_t` and `const std::vector<Edge>&`.
- `vertex_count()` and `edge_count()` accessors.
- `neighbors()` returning `std::span<const Vertex>`.

The constructor and methods have declarations only; the CSR implementation and
its tests are not yet present.
