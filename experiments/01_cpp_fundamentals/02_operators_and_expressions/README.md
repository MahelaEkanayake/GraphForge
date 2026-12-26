# Lesson 02 — Operators and Expressions

**Status: Completed.**

## Concepts demonstrated

- Arithmetic, assignment, comparison, and logical operators.
- Bitwise AND, OR, XOR, and NOT.
- Left and right shifts.
- Prefix and postfix increment.
- Operator precedence and parentheses.
- Integer versus floating-point division.
- Unsigned wraparound and the distinction from signed-overflow undefined behaviour.

## GraphForge connection

These operations appear in index validation, loop conditions, flag handling,
and numerical algorithms such as PageRank. Use checked reasoning for offsets
and counts; do not rely on accidental integer wraparound.

## Build and run

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/operators_experiment
./build/operators_experiment
```
