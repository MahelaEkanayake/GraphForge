# Experiment 01.01 — Types and Type Aliases

**Status: Assigned; execution/result not yet recorded.**

## Objective

Explore fixed-width integer types, `using` aliases, `std::pair`, and object
sizes. This experiment prepares the `Graph::Vertex` and `Graph::Edge` aliases.

## Suggested source

Create `main.cpp` using `std::uint32_t` as `Vertex` and
`std::pair<Vertex, Vertex>` as `Edge`. Print the source and destination of an
edge and inspect `sizeof(Vertex)` and `sizeof(Edge)`.

## Build

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/types_experiment
./build/types_experiment
```

## Learning notes

Record the observed sizes and explain why fixed-width vertex identifiers can
matter when storing millions of graph edges.
