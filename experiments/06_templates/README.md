# Stage 06 — Templates and Generic Programming

**Status: COMPLETED — Lessons 01–12 implemented, compiled, and executed.**

Stage 06 develops C++ templates from basic function and class templates through
advanced generic programming and compile-time techniques. The final experiment
combines the stage's major features in a small reusable GraphForge-style
component. All 12 lessons are standalone C++20 experiments. Generated
executables belong in each lesson's local `build/` directory and are excluded
from version control.

## Learning objectives

After completing this stage, you should be able to:

- Write function and class templates and understand template argument
  deduction, multiple template parameters, and non-type template parameters.
- Use full and partial class-template specialisation and function-template
  overloading appropriately.
- Write variadic templates, inspect parameter-pack sizes, and expand packs
  recursively or with fold expressions.
- Understand forwarding references, reference collapsing, `std::move`, and
  `std::forward`, and write generic forwarding wrappers.
- Inspect and transform types using `std::type_traits`.
- Express generic interfaces with standard and custom C++20 Concepts,
  `requires` clauses, and requires-expressions.
- Distinguish template recursion, `constexpr` evaluation, and immediate
  `consteval` functions.
- Use `std::integer_sequence`, `std::index_sequence`, and tuple expansion for
  compile-time index generation.
- Combine these features in reusable graph-oriented utilities without
  mistaking a learning component for the production graph engine.

## Completed lesson sequence

| Lesson | Experiment directory | Topics covered |
|---|---|---|
| 01 | `01_function_templates/` | Function-template declarations and definitions, type deduction, explicit template arguments, generic arithmetic and display helpers, GraphForge-style aggregation |
| 02 | `02_template_argument_deduction/` | By-value, lvalue-reference, const-reference, pointer, and forwarding-reference deduction; mixed-type parameters; deduction limitations |
| 03 | `03_multiple_template_parameters/` | Multiple type parameters, mixed-type operations, `decltype`, non-type template parameters, `std::array` extent deduction |
| 04 | `04_class_templates/` | Class-template instantiations, `ValueBox`, `Pair`, generic dynamic-array storage, const access, insertion overloads, GraphForge metric storage |
| 05 | `05_template_specialization/` | Primary templates, full and partial class-template specialisation, pointer-pattern specialisation, and function-template overloading |
| 06 | `06_variadic_templates/` | Template and function parameter packs, `sizeof...`, recursive pack expansion, base cases, generic sums, event logging |
| 07 | `07_parameter_packs_and_fold_expressions/` | Unary and binary left/right folds, logical folds, comma folds, empty-pack identities, compile-time checks, metric aggregation |
| 08 | `08_perfect_forwarding/` | Forwarding references, reference collapsing, named-parameter lvalue expressions, `std::move`, `std::forward`, `decltype(auto)`, generic invocation and factories |
| 09 | `09_type_traits/` | Type-property traits, type identity and compatibility, `remove_reference`, `remove_cv`, `remove_cvref`, `decay`, conditional types, numeric metric processing |
| 10 | `10_concepts_and_constraints/` | Standard and custom Concepts, constrained templates and overloads, requires-clauses, simple/type/compound/nested requirements, graph metric and node concepts |
| 11 | `11_template_metaprogramming/` | Recursive factorial templates, `constexpr`, `consteval`, integer and index sequences, tuple expansion, compile-time validation |
| 12 | `12_graphforge_template_integration/` | Constrained `MetricSeries`, vector-backed graph-node storage, perfect-forwarding insertion and invocation, metric concepts, fold aggregation, event logging, compile-time node indices |

## Build convention

From an individual lesson directory, compile into its local `build/` directory:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

For Lesson 12, add the local include directory because the experiment has a
reusable header under `include/`:

```bash
cd experiments/06_templates/12_graphforge_template_integration
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic \
    -Iinclude main.cpp -o build/graphforge_templates
./build/graphforge_templates
```

All 12 lesson programs were independently rebuilt with C++20 and
`-Wall -Wextra -Wpedantic` and executed successfully during the Stage 06
review. The build output is intentionally not recorded in Git; the source and
this guide are the reproducible evidence.

## Important language and design notes

- Class templates can be partially specialised. Function templates cannot be
partially specialised; use overloads when function behaviour must vary by
parameter pattern. Full function-template specialisation is a separate feature
and should be organised carefully with declarations visible before relevant
instantiations.
- A forwarding reference is a deduced `T&&` function parameter. A named
parameter is an lvalue expression, so forwarding wrappers use
`std::forward<T>(value)` to preserve the caller's value category.
- Fold expressions have four forms: unary left, unary right, binary left, and
binary right. Empty unary folds are valid only for the operators with defined
identities; binary folds can supply an explicit initial value.
- Type traits and Concepts complement each other. Traits inspect or transform
types; Concepts express requirements that constrain generic interfaces.
- A `constexpr` function may be evaluated at compile time or runtime. A
`consteval` function is an immediate function and its calls must be constant
expressions.
- Perfect forwarding and compile-time generation do not automatically make a
program faster. They provide generic interfaces and compile-time capabilities;
performance still needs to be measured in the target workload.

## GraphForge integration scope and limitations

Lesson 12 is a learning component, not the production graph engine. It uses a
simple vector-backed `Graph` containing node IDs, labels, and stored degree
values. It does not implement CSR adjacency storage, edge ownership, graph
construction from an edge list, BFS, PageRank, parallel execution, or a thread
pool.

The experiment also demonstrates two API considerations that must be handled
in a production design:

- References returned by `Graph::emplace_node()` can be invalidated by a later
`std::vector` reallocation. Callers must not retain such references across
operations that may grow the vector, or the container/API must provide a
stronger stability guarantee.
- `MetricSeries::sum()` converts values to `double` for reporting. This is
convenient for mixed numeric metrics, but `double` cannot represent every
possible large integer exactly. Exact integer aggregation requires a suitably
wide integer result type and overflow policy.

The production CSR graph remains a separate implementation milestone. See
[`docs/PROJECT_PLAN.md`](../../docs/PROJECT_PLAN.md) for the engine plan.

## Next stage

Stage 07 — Advanced Move Semantics and Resource Management — is complete with
12 implemented and executed experiments. Proceed to Stage 08 — Multithreading,
which introduces thread lifecycle and the foundations for a concurrent GraphForge
worker model. The Stage 07 guide is in
[`experiments/07_move_semantics/README.md`](../07_move_semantics/README.md), and
the cross-stage curriculum is maintained in
[`docs/LEARNING_PATH.md`](../../docs/LEARNING_PATH.md).
