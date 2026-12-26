# Stage 02 — Object-Oriented Programming

**Status: Completed — all 12 experiments have been implemented, compiled, and run.**

This stage develops class-based design from basic objects through inheritance,
polymorphism, abstract interfaces, and object-oriented design principles. The
experiments use small GraphForge-inspired examples; they are learning exercises,
not production graph-algorithm implementations.

## Completed lessons

| Lesson | Directory | Main concepts demonstrated |
|---|---|---|
| 01 | [`01_classes_and_objects/`](01_classes_and_objects/) | Classes, objects, data members, member functions, independent object state, `class` versus `struct` |
| 02 | [`02_constructors_and_destructors/`](02_constructors_and_destructors/) | Default and parameterised constructors, member-initialiser lists, destruction order, object lifetime |
| 03 | [`03_encapsulation_and_access_control/`](03_encapsulation_and_access_control/) | `private` and `public`, getters, controlled operations, class invariants |
| 04 | [`04_this_pointer_and_member_functions/`](04_this_pointer_and_member_functions/) | `this`, const member functions, returning `*this`, method chaining, object identity |
| 05 | [`05_static_members/`](05_static_members/) | Static data members, static member functions, shared class-level state |
| 06 | [`06_composition_and_aggregation/`](06_composition_and_aggregation/) | Has-a relationships, member-object lifetime, non-owning association, declaration/destruction order |
| 07 | [`07_inheritance/`](07_inheritance/) | Base and derived classes, public inheritance, protected access, constructor/destructor order |
| 08 | [`08_function_overriding_and_polymorphism/`](08_function_overriding_and_polymorphism/) | Virtual functions, overriding, `override`, base references, runtime polymorphism |
| 09 | [`09_virtual_functions_and_dynamic_binding/`](09_virtual_functions_and_dynamic_binding/) | Static versus dynamic binding, function hiding, virtual dispatch, vtable/vptr implementation concepts |
| 10 | [`10_abstract_classes_and_interfaces/`](10_abstract_classes_and_interfaces/) | Pure virtual functions, abstract classes, interface-style contracts, polymorphic use through base references |
| 11 | [`11_virtual_destructors/`](11_virtual_destructors/) | Virtual destructors, polymorphic destruction, `std::unique_ptr` through a base interface |
| 12 | [`12_solid_principles/`](12_solid_principles/) | SRP, OCP, LSP, ISP, DIP, interface-based composition and dependency injection |

## Key design lessons

- Encapsulation protects object invariants; expose operations rather than
  unrestricted mutable state.
- Composition ties a member object's lifetime to its containing object. A
  non-owning pointer or reference expresses an association only when its
  lifetime contract is respected; a raw pointer alone does not define ownership.
- Public inheritance should model a genuine substitutable is-a relationship.
- Runtime polymorphism requires virtual functions. Use `override` so the
  compiler checks the intended override.
- A polymorphic base class intended for deletion through base pointers should
  generally provide a public virtual destructor.
- Abstract interfaces can separate algorithm behaviour from callers. SOLID
  principles help keep responsibilities and dependencies focused.
- Virtual dispatch and inheritance are design tools, not defaults for every
  component; use them where the abstraction is useful.

## Build convention

Each lesson is a standalone `main.cpp`. From a lesson directory, compile and
run it using the ignored local build directory:

```bash
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o build/experiment
./build/experiment
```

The experiments were run with C++20 and warnings enabled. For the virtual
destructor lesson, additional checks were enabled with
`-Wnon-virtual-dtor -Wdelete-non-virtual-dtor`.

## GraphForge application

The concepts from this stage will inform the design of the `Graph` abstraction
and later reusable components. The current `include/graphforge/graph.hpp` is
only an interface scaffold: it does not yet contain a CSR implementation or
validated graph operations. Graph storage and algorithm interfaces will be
designed and tested during the implementation milestones.

## Next stage

Proceed to [Stage 03 — Memory Management](../03_memory_management/README.md).
It develops object lifetime, resource ownership, RAII, smart pointers, and
exception-safe design in greater depth.
