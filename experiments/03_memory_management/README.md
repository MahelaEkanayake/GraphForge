# Stage 03 — Memory Management and Resource Ownership

**Status: Next learning stage — not started.**

Stage 01 introduced automatic and dynamic storage, `new`/`delete`, standard
containers, and a first `std::unique_ptr` example. Stage 02 used
`std::unique_ptr` to demonstrate destruction through a polymorphic base-class
interface. This stage develops the reasoning behind those examples: who owns a
resource, how long it remains valid, and how cleanup remains correct when
operations fail.

## Learning objectives

By the end of this stage, be able to:

- Distinguish object lifetime, storage duration, and resource lifetime.
- Explain ownership and non-owning access contracts.
- Apply RAII to resources such as memory, files, locks, and other handles.
- Choose between `std::unique_ptr`, `std::shared_ptr`, and `std::weak_ptr` when
  dynamic ownership is actually required.
- Understand copying, ownership transfer, and the Rule of Zero/Three/Five.
- Recognise leaks, dangling pointers/references, double deletion, cycles, and
  exception-safety problems.
- Validate resource-management code with compiler warnings and suitable
  sanitiser or diagnostic tools where available.

## Planned lesson sequence

1. Object lifetime, storage duration, and resource lifetime.
2. Ownership models: owning handles versus non-owning pointers, references,
   views, and spans.
3. RAII and deterministic resource acquisition/release.
4. Dynamic allocation, allocation failure, leaks, dangling access, and double
   deletion.
5. `std::unique_ptr`, custom deleters, and transfer of exclusive ownership.
6. `std::shared_ptr`, reference counting, and `std::weak_ptr`.
7. Copy construction and copy assignment; shallow versus deep copying.
8. Rule of Zero and designing resource-owning types with standard-library
   members.
9. Rule of Three and the risks of manually managing a resource.
10. Rule of Five and introductory move operations; Stage 07 revisits value
    categories, move semantics, and forwarding in greater depth.
11. Exception safety and resource cleanup when construction or operations fail.
12. A small resource-owning component with tests for lifetime and ownership.

The sequence may be adjusted as experiments are developed, while preserving
these learning objectives.

## GraphForge application

GraphForge's graph storage is expected to use standard-library containers such
as `std::vector` so resource ownership remains explicit and the implementation
can follow the Rule of Zero where practical. Non-owning views such as
`std::span` must not outlive the storage they refer to. Custom allocation and
manual resource management should be introduced only when there is a clear
requirement and tests justify the added complexity.

## Build convention

Keep source code and notes in this directory. Put generated executables and
other build products in a local `build/` subdirectory, which is excluded by the
repository `.gitignore`:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

See the [full learning path](../../docs/LEARNING_PATH.md).
