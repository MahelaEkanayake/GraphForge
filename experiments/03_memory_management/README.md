# Stage 03 — Memory Management and Resource Ownership

**Status: Completed — all 10 experiments have been implemented, compiled, and run.**

Stage 03 develops the reasoning behind safe resource management: who owns an
object or resource, how long it remains valid, and how cleanup behaves when
control flow exits early. The examples use small GraphForge-inspired types and
are learning experiments rather than production graph-storage code.

## Learning objectives

By completing this stage, you should be able to:

- Distinguish object lifetime from storage duration and understand how pointer
  lifetime differs from the lifetime of a dynamically allocated object.
- Apply RAII to resources such as file handles and dynamic memory.
- Explain the risks of manual `new`/`delete`, including leaks, dangling
  pointers, mismatched deallocation, and double deletion.
- Choose between exclusive ownership (`std::unique_ptr`), shared ownership
  (`std::shared_ptr`), and non-owning observation (`std::weak_ptr`).
- Express borrowing and ownership transfer through function interfaces.
- Implement deep-copy and move operations for a class that manually owns a
  resource.
- Prefer the Rule of Zero when standard-library resource-managing members are
  suitable.
- Use compiler warnings and AddressSanitizer/LeakSanitizer to investigate
  memory-management defects.

## Completed lessons

| Lesson | Directory | Main concepts demonstrated |
|---|---|---|
| 01 | [`01_object_lifetime_and_storage_duration/`](01_object_lifetime_and_storage_duration/) | Automatic, static, and dynamic storage duration; object and pointer lifetimes; scope-based destruction |
| 02 | [`02_raii/`](02_raii/) | Resource Acquisition Is Initialization; constructor acquisition; destructor cleanup; early return; non-copyable file-handle wrapper |
| 03 | [`03_dynamic_memory_management/`](03_dynamic_memory_management/) | `new`, `delete`, `new[]`, `delete[]`, memory leaks, null deletion, and leak detection with AddressSanitizer/LeakSanitizer |
| 04 | [`04_unique_ptr/`](04_unique_ptr/) | `std::unique_ptr`, exclusive ownership, `std::make_unique`, `std::move`, borrowing through `get()`, `reset()`, and array specialization |
| 05 | [`05_shared_ptr/`](05_shared_ptr/) | `std::shared_ptr`, shared ownership, strong reference counts, and `use_count()` |
| 06 | [`06_weak_ptr/`](06_weak_ptr/) | `std::weak_ptr`, `lock()`, expired observations, and breaking circular ownership |
| 07 | [`07_ownership_and_resource_management/`](07_ownership_and_resource_management/) | Owning versus borrowing APIs; references, optional raw pointers, `unique_ptr` transfer, and shared ownership |
| 08 | [`08_copy_semantics/`](08_copy_semantics/) | Shallow versus deep copying, copy constructor, copy assignment, self-assignment, and independent storage |
| 09 | [`09_move_semantics/`](09_move_semantics/) | Rvalue references, `std::move`, move constructor, move assignment, moved-from state, and `noexcept` |
| 10 | [`10_rule_of_zero_three_five/`](10_rule_of_zero_three_five/) | Rule of Zero, Three, and Five; using `std::vector` to delegate resource management |

## Important observations and design guidance

- A pointer is not automatically an owner. A raw pointer or reference normally
  expresses access; the lifetime and ownership contract must be established by
  the surrounding design.
- `std::unique_ptr` is the default choice for exclusive dynamic ownership.
  Transfer ownership with moves; use `.get()` only to create a non-owning view.
- Use `std::shared_ptr` only when shared lifetime ownership is genuinely
  required. Its reference counting has runtime and control-block costs.
- Use `std::weak_ptr` for observation that must not extend object lifetime,
  including when breaking shared-ownership cycles.
- `std::shared_ptr` does not make the managed object's data thread-safe.
- For manually managed resources, copy and move operations must preserve the
  ownership invariant. The custom `GraphWeights` examples demonstrate the
  Rule of Three/Five mechanics.
- Prefer the Rule of Zero when standard-library members such as `std::vector`
  can manage resources. It reduces custom lifetime code and the risk of
  ownership bugs.
- Moved-from standard-library objects remain valid but their state is generally
  unspecified unless a specific guarantee applies. Do not assume a moved-from
  `std::vector` is always empty.
- In the move-semantics experiment, self-move assignment is deliberately
  demonstrated. GCC may emit `-Wself-move`; this warning is expected for that
  intentional test and the self-move demonstration can be removed from routine
  warning-clean builds.

## AddressSanitizer leak experiment

`03_dynamic_memory_management/leak_demo.cpp` intentionally omits `delete[]`
to demonstrate leak detection. It is a diagnostic exercise, not a production
example. Build and run it separately:

```bash
cd experiments/03_memory_management/03_dynamic_memory_management

g++ -std=c++20 -Wall -Wextra -Wpedantic \
    -fsanitize=address -fno-omit-frame-pointer -g \
    leak_demo.cpp -o build/leak_demo

ASAN_OPTIONS=detect_leaks=1 ./build/leak_demo
```

On a supported Linux toolchain, LeakSanitizer should report the intentionally
unreleased allocation. The exact diagnostic includes environment-dependent
addresses and runtime details.

## Build convention

Each lesson is a standalone `main.cpp`. From an individual lesson directory:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

For the move-semantics lesson, the deliberate self-move demonstration can
produce a compiler warning. All generated executables belong in the ignored
local `build/` directory and should not be committed.

## GraphForge application

The engine's graph storage should use standard-library containers such as
`std::vector` where they fit the data model, allowing the Rule of Zero to
manage memory safely. A `std::span` or reference returned from graph storage is
a non-owning view and must not outlive the object or storage it refers to.
Ownership should remain explicit: a graph manager or graph value should own
the storage, while algorithms generally borrow it for the duration of a call.

These experiments establish resource-management foundations. They do not yet
implement GraphForge's CSR storage, graph algorithms, or a custom allocator.

## Next stage

Proceed to [Stage 04 — Standard Template Library (STL)](../04_stl/README.md).
It studies containers, iterators, algorithms, complexity, and data-structure
selection for GraphForge.
