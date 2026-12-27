# Stage 05 — Lambdas and Callable Objects

**Status: COMPLETED — Lessons 01–12 implemented, compiled, and executed.**

Stage 05 develops modern C++ lambda expressions from their closure-object
fundamentals through capture semantics, callable abstractions, lifetime safety,
and performance measurement. The final lesson combines the techniques in a
small sequential GraphForge-style graph-analysis program. Each lesson is a
standalone C++20 experiment; generated executables belong in the local ignored
`build/` directory and are not repository content.

## Learning objectives

By completing this stage, you should be able to:

- Explain closure types, closure objects, and the generated call operator.
- Choose between value, reference, default, and mixed capture modes.
- Use `mutable` lambdas to maintain independent captured state.
- Initialize captures and transfer ownership with move captures.
- Write generic lambdas and use them with different compatible types.
- Specify return types and use `constexpr` and `consteval` lambdas.
- Supply predicates, comparators, transformations, and accumulation
  operations to STL algorithms.
- Recognise dangling captures and select an appropriate ownership strategy.
- Compare lambdas, function objects, function pointers, and `std::function`.
- Measure closure sizes and callable workloads without treating one
  microbenchmark as a universal performance guarantee.

## Completed lesson sequence

| Lesson | Experiment directory | Topics covered |
|---|---|---|
| 01 | `01_lambda_basics/` | Lambda syntax, closure objects/types, call operators, return-type deduction, use with basic STL algorithms |
| 02 | `02_value_and_reference_capture/` | Value snapshots, reference access, modifying the original, closure copying, capture lifetime basics |
| 03 | `03_default_capture_modes/` | `[=]`, `[&]`, mixed captures, used-variable capture, globals and static-storage variables, `this` capture considerations |
| 04 | `04_mutable_lambdas/` | Default `const` call operator, `mutable`, independent state, closure copying, stateful callbacks |
| 05 | `05_init_move_captures/` | Init captures, expression captures, reference init captures, `std::move`, `unique_ptr` and vector move captures, move-only closures |
| 06 | `06_generic_lambdas/` | `auto` parameters, generic call operators, `const auto&`, generic predicates/comparators, compatible graph-node types |
| 07 | `07_explicit_return_constexpr/` | Trailing return types, mixed return expressions, `decltype`, `static_assert`, `constexpr`, `consteval`, compile-time calculations |
| 08 | `08_lambdas_with_stl_algorithms/` | Lambdas with `count_if`, `find_if`, `transform`, `sort`, `remove_if`, `accumulate`, and `for_each` |
| 09 | `09_lambda_lifetime/` | Closure versus referent lifetime, dangling references and pointers, `this` versus `*this`, `shared_ptr` and `weak_ptr` captures |
| 10 | `10_function_objects_std_function/` | Functors and `operator()`, function pointers, `std::function`, type erasure, callback collections, empty and move-only callables |
| 11 | `11_lambda_performance/` | Closure sizes, large-object captures, move capture, callable benchmarks, optimization modes, measurement caveats |
| 12 | `12_graphforge_integration/` | Sequential adjacency-list analysis using capture factories, predicates, generic lambdas, sorting, filtering, accumulation, and move capture |

## Build convention

From an individual lesson directory, compile into its local `build/` folder:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

For the Stage 11 performance experiment, build separate debug and optimized
executables:

```bash
g++ -std=c++20 -O0 -g -Wall -Wextra -Wpedantic \
    main.cpp -o build/lambda_performance_debug
./build/lambda_performance_debug

g++ -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Wpedantic \
    main.cpp -o build/lambda_performance
./build/lambda_performance
```

The Stage 12 integration example was also compiled and run with both `-O0`
and `-O2`. All 12 lesson sources were independently compiled and executed
with C++20 and `-Wall -Wextra -Wpedantic` during the Stage 05 review. The
optimized Stage 11 benchmark and optimized Stage 12 integration executable
were also built and run successfully.

## Recorded performance observations

The Stage 11 callable benchmark uses 5,000,000 state-dependent invocations per
repetition, five repetitions, and reports the median. The corrected benchmark
feeds each invocation from the previous result and makes the final checksum
observable. The following values are the user's recorded measurements for one
run; they are workload-, compiler-, standard-library-, and machine-specific.

| Build | Direct lambda | Function pointer | `std::function` |
|---|---:|---:|---:|
| Debug (`-O0 -g`) | 6.49914 ms | 7.40195 ms | 48.9137 ms |
| Optimized (`-O2 -DNDEBUG`) | 2.05993 ms | 4.01044 ms | 4.65513 ms |

All three callable approaches produced the same checksum within each run.
The original optimized benchmark was discarded because the compiler could
fold the predictable loop into a result that did not meaningfully measure
repeated callable invocation. The revised recurrence-dependent workload makes
that particular shortcut harder, but it remains a microbenchmark: compiler
optimizations, CPU frequency, background load, call devirtualization, and the
standard-library implementation can affect the results. These measurements
are observations, not general performance guarantees or a substitute for
benchmarking GraphForge's real workloads.

The captured terminal output did not record the compiler version or CPU model.
Future benchmark records should include those details along with the build flags.

The same run observed these object sizes:

| Object | Observed size |
|---|---:|
| Empty-capture closure | 1 byte |
| Closure capturing one `int` by value | 4 bytes |
| Closure capturing one `int` by reference | 8 bytes |
| Closure capturing a `std::vector<int>` by value | 24 bytes |
| Closure capturing that vector by reference | 8 bytes |
| `std::function<int(int)>` | 32 bytes |

These sizes are implementation-dependent. A vector-capturing closure stores a
`std::vector` object; `sizeof` does not include the vector's separately
allocated element buffer.

## GraphForge design implications

- Use direct lambdas or callable templates when the callable type is known at
  compile time and runtime type erasure is not needed.
- Use `std::function` for runtime-configurable callback storage when its
  copy-constructible-target requirement in C++20 is acceptable; account for
  type-erasure and possible allocation overhead.
- Prefer value or move captures when a callback must own its state beyond the
  creating scope. A raw pointer captured by value does not own its pointee.
- Use reference captures only when the referenced object's lifetime is
  guaranteed for every invocation. Lifetime safety and thread safety are
  separate concerns.
- Use `shared_ptr` capture when shared ownership is required, and `weak_ptr`
  when a callback should observe an object without keeping it alive.
- Avoid copying large graph structures merely to read them. Borrow them for
  bounded synchronous operations or transfer ownership when a task should own
  its input.
- Treat mutable captured state as ordinary shared state if the same closure
  can be invoked concurrently; synchronise it or use independent state.
- Use STL algorithms with predicates, comparators, transformations, and
  reductions where they make the operation clearer, while preserving each
  algorithm's requirements (for example, strict weak ordering for sorting).

Lesson 12 is a standalone, sequential undirected-graph demonstration using an
adjacency list. It validates degree metrics and the handshake lemma, but it is
not the production CSR graph implementation and does not implement BFS,
PageRank, a thread pool, or parallel graph processing. The root engine remains
a separate implementation track described in
[`docs/PROJECT_PLAN.md`](../../docs/PROJECT_PLAN.md).

## Next stage

Stage 06 — Templates and Generic Programming — is now complete with 12
implemented and executed experiments. Proceed to Stage 07 — Advanced Move
Semantics. The Stage 06 guide is in
[`experiments/06_templates/README.md`](../06_templates/README.md), and the
complete curriculum overview is in
[`docs/LEARNING_PATH.md`](../../docs/LEARNING_PATH.md).
