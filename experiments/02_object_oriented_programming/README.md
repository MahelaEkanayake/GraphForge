# Stage 02 — Object-Oriented Programming

**Status: Next learning stage — not started.**

Classes and objects are intentionally taught here rather than being duplicated
inside Stage 01 fundamentals.

## Planned lessons

1. Classes, objects, data members, member functions, and access specifiers.
2. Constructors, member-initializer lists, destructors, and object invariants.
3. Encapsulation and controlled public interfaces.
4. The `this` pointer, const member functions, and static members.
5. Composition and aggregation; modelling object relationships.
6. Inheritance, overriding, and runtime polymorphism.
7. Virtual functions, abstract classes, interfaces, and virtual destructors.
8. Applying object-oriented design to GraphForge's `Graph` and algorithm interfaces.

The exact sequence may be refined as the experiments progress, but the stage
will build from simple classes to object relationships and polymorphism.

## GraphForge application

Design the graph abstraction so that its representation is encapsulated and
its public operations preserve graph invariants. The existing
`include/graphforge/graph.hpp` is only an initial project scaffold; it is not a
completed implementation or evidence that this learning stage is complete.

## Experiment convention

Keep source code and notes in this directory. Put generated executables and
other build products in a local `build/` subdirectory, which is excluded by the
repository `.gitignore`.

See the [full learning path](../../docs/LEARNING_PATH.md).
