# Stage 03 — Memory Management and Resource Ownership

**Status: Planned.**

Stage 01 introduced storage duration, stack/heap terminology, `new`/`delete`,
`std::vector`, and a first example of `std::unique_ptr`. This stage studies
resource management in depth and develops safe ownership practices for larger
C++ systems.

## Topics

- Object lifetime, resource lifetime, and ownership contracts.
- RAII and exception-safe resource acquisition/release.
- `std::unique_ptr`, `std::shared_ptr`, and `std::weak_ptr`.
- Copying versus transferring ownership.
- Rule of Zero, Rule of Three, and Rule of Five.
- Allocation failure, resource leaks, and invalidated references/pointers.

## GraphForge application

Keep graph storage and execution resources under clear ownership. Prefer
standard-library containers and Rule-of-Zero designs unless a measured and
well-documented requirement justifies lower-level resource management.

## Experiment convention

Keep source code and notes in this directory. Put generated executables and
other build products in a local `build/` subdirectory, which is excluded by the
repository `.gitignore`.

See the [full learning path](../../docs/LEARNING_PATH.md).
