# Stage 07 — Advanced Move Semantics and Perfect Forwarding

**Status: Planned. This stage extends the move-operation foundations introduced in Stage 03.**

Stage 03 introduces move constructors, move assignment, `std::move`, and
resource transfer in the context of ownership management. This later stage
will study the language rules and generic-programming techniques behind
value categories and forwarding in greater depth.

## Planned topics

- Lvalue, xvalue, and prvalue expressions.
- Reference collapsing and forwarding references.
- Template argument deduction for forwarding references.
- `std::move` versus `std::forward`.
- Perfect forwarding and forwarding constructors/functions.
- Move-aware generic interfaces and move-only types.
- Copy elision, return value optimisation, and when explicit moves are harmful.
- `noexcept` move operations and their interaction with standard containers.
- `std::move_if_noexcept` and exception-safety trade-offs.

## GraphForge application

Use these techniques selectively when designing generic task submission,
container elements, graph-loading interfaces, and execution infrastructure.
Prefer clear value and ownership contracts over adding forwarding machinery
where ordinary references or value parameters are sufficient.

## Experiment convention

Keep source code and notes in this directory. Put generated executables and
other build products in a local `build/` subdirectory, which is excluded by the
repository `.gitignore`.

See the [full learning path](../../docs/LEARNING_PATH.md) for the curriculum
and the expected learning workflow.
