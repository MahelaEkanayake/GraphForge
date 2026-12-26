# Lesson 05 — References and Pointers

**Status: Completed.**

## Concepts demonstrated

- Object addresses and the address-of operator.
- References as aliases to existing objects.
- Pointers, dereferencing, and pointer reassignment.
- `nullptr` and guarded pointer access.
- Pass by value, reference, and pointer.
- Read-only access through a const reference.

## GraphForge connection

Large graph objects should generally be passed by reference rather than copied.
Read-only algorithm interfaces will use const references and non-owning views
where their lifetime contracts are clear.

## Build and run

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/references_experiment
./build/references_experiment
```
