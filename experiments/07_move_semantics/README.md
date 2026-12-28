# Stage 07 — Advanced Move Semantics and Resource Management

**Status: COMPLETED — Lessons 01–12 implemented, compiled, and executed.**

Stage 07 deepens the move-operation foundations introduced during Stage 03 and
builds on the forwarding-reference and template foundations studied in Stage
06. The stage focuses on value categories, resource ownership, moved-from
invariants, generic forwarding, and RAII. Its final lesson brings these ideas
together in a standalone GraphForge-style task-processing demonstration.

The experiments use C++20 and the repository's standard warning flags:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

Run each command from the corresponding lesson directory. Generated binaries,
logs, and other build outputs must remain inside that directory and must not be
committed.

### Verify the complete stage

From this directory, run the verification script to compile and execute all 12
experiments with warnings treated as errors:

```bash
./verify_all.sh
```

The script uses `${CXX:-g++}` and these flags:
`-std=c++20 -Wall -Wextra -Wpedantic -Werror`. It creates each lesson's local
`build/` directory before compiling and runs the program from its lesson
directory. The working directory matters for Lessons 11 and 12 because those
experiments write their demonstration files under `build/`.

The Stage 07 source set was verified with GCC 14.2.0: all 12 experiments
compiled with `-Werror` and executed successfully. Lesson 12 was also verified
with the same warning-as-error policy in the user's GCC 15 environment.

## Learning objectives

After completing this stage, you should be able to:

- Distinguish lvalues, xvalues, and prvalues, and reason about reference binding
  and reference collapsing.
- Implement move constructors and move assignment operators that preserve
  class invariants, including the state of moved-from objects.
- Apply the Rule of Zero, Three, and Five and understand when a custom resource
  wrapper is justified.
- Explain the purpose of `noexcept` move operations and `std::move_if_noexcept`.
- Design move-only types and transfer them through standard containers.
- Understand guaranteed prvalue copy elision and optional NRVO.
- Use move iterators and move algorithms without confusing element movement
  with erasing the source container.
- Write forwarding-reference interfaces and preserve value categories with
  `std::forward`.
- Manage memory, files, and shared observations through smart pointers and RAII.
- Apply these techniques in task-creation, queue-transfer, and snapshot examples.

## Completed lesson sequence

| Lesson | Experiment directory | Topics covered |
|---|---|---|
| 01 | `01_value_categories/` | Lvalues, xvalues, prvalues, reference binding, named rvalue-reference expressions, `decltype` |
| 02 | `02_move_constructor/` | Move construction, ownership transfer, source-state reset, custom resource invariants |
| 03 | `03_move_assignment/` | Move assignment, releasing previous destination ownership, self-move protection |
| 04 | `04_rule_of_zero_three_five/` | Copy/move special members, deep-copy behaviour, Rule of Zero, Three, and Five |
| 05 | `05_noexcept_move_semantics/` | `noexcept`, `std::move_if_noexcept`, and vector relocation behaviour |
| 06 | `06_moved_from_objects/` | Valid-but-unspecified standard-library states and explicit custom moved-from contracts |
| 07 | `07_move_only_types/` | Deleted copy operations, `std::unique_ptr`, move-only tasks and ownership transfer |
| 08 | `08_copy_elision/` | Guaranteed prvalue elision, NRVO, and `-fno-elide-constructors` comparison |
| 09 | `09_move_iterators/` | `std::make_move_iterator`, `std::move`, `std::ranges::move`, and move-only container elements |
| 10 | `10_perfect_forwarding_revisited/` | Forwarding references, reference collapsing, `std::forward`, forwarding constructors, `std::invoke` |
| 11 | `11_resource_management/` | `unique_ptr`, `shared_ptr`, `weak_ptr`, custom deleters, RAII file ownership, exception cleanup |
| 12 | `12_graphforge_integration/` | Move-aware tasks, perfect-forwarding factory, queue transfer, invariants, snapshots, RAII audit log |

## Important language and design notes

- `std::move` is a cast to an rvalue-reference type; it does not itself move a
  resource. The receiving operation determines whether a move occurs.
- `std::forward<T>` conditionally preserves the value category represented by
  the deduced template argument. A named forwarding-reference parameter is an
  lvalue expression inside its function.
- Defaulted move operations move class-type members, but scalar members are
  copied. If a class invariant couples metadata (for example, an element count)
  with an owned resource, custom move operations may be required to reset the
  source metadata.
- A moved-from standard-library object is generally valid but may have an
  unspecified state. A user-defined type should document and maintain its own
  moved-from invariant.
- A move iterator makes dereference produce an rvalue reference; it does not
  clear or resize the source container. Container insertion with move
  iterators can grow a destination, whereas the `std::move` and
  `std::ranges::move` algorithms require a valid output range.
- `std::move_if_noexcept` chooses a reference category. The operation that
  consumes the result performs the copy or move.
- Guaranteed C++17 prvalue copy elision differs from NRVO, which remains an
  optional optimisation for a named local return object. Avoid adding
  `std::move` to a local return when it would prevent NRVO.
- RAII applies to all scoped resources, including files and locks, not just
  dynamically allocated memory. Prefer exclusive ownership by default; use
  shared ownership only when multiple components truly need to co-own a
  resource's lifetime.

## GraphForge integration scope and limitations

Lesson 12 demonstrates a move-only `GraphTask`, constrained forwarding
constructors, a forwarding task factory, and a task queue that transfers tasks
using move iterators. It creates a value snapshot and writes an audit log using
an RAII-managed `std::ofstream`.

The queue is deliberately single-threaded. It has no mutex, condition variable,
worker threads, cancellation protocol, or concurrent shutdown semantics. The
snapshot is a task summary, not a graph snapshot of the production CSR data
structure. The example does not implement CSR storage, BFS, PageRank, or the
production GraphForge executor. Those remain separate engineering milestones.

The next stage is Stage 08 — Multithreading. The full learning curriculum
and project status are maintained in [`docs/LEARNING_PATH.md`](../../docs/LEARNING_PATH.md)
and [`docs/PROJECT_PLAN.md`](../../docs/PROJECT_PLAN.md).
